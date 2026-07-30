#include "Application.hpp"

#include "gl/Framebuffer.hpp"
#include "gl/Shader.hpp"
#include "gl/ScreenQuad.hpp"
#include "gl/Texture2D.hpp"
#include "math/Mat4.hpp"
#include "platform/Win32Window.hpp"
#include "render/BloomPass.hpp"
#include "render/BoxRenderer.hpp"
#include "render/TableRenderer.hpp"
#include "render/WaterMesh.hpp"
#include "sim/WaveSimulation.hpp"

#include <glad/gl.h>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace
{
    // A fixed oblique camera looking down at the table.
    constexpr Vec3 kCameraEye{0.0f, 1.35f, 2.1f};
    constexpr Vec3 kCameraTarget{0.0f, 0.0f, 0.0f};
    constexpr Vec3 kCameraUp{0.0f, 1.0f, 0.0f};
    constexpr float kFovYRadians = 45.0f * std::numbers::pi_v<float> / 180.0f;
}

Application::Application()
{
    m_window = std::make_unique<Win32Window>(m_width, m_height, "Realtime Water");
    m_window->framebufferSize(m_width, m_height);

    m_quad = std::make_unique<ScreenQuad>();
    m_composite = std::make_unique<Shader>("render/fullscreen.vert", "render/composite.frag");

    m_sim = std::make_unique<WaveSimulation>(kGridSize, kGridSize);
    m_table = std::make_unique<TableRenderer>();
    m_mesh = std::make_unique<WaterMesh>(kMeshResolution);
    m_boxRenderer = std::make_unique<BoxRenderer>();

    createObstacles();
    createScreenTargets(m_width, m_height);
}

void Application::createObstacles()
{
    // A double slit wall across the middle of the table. A drop on the near
    // side sends a wave through both slits, and the two emerging arcs build
    // the classic interference pattern on the far side. The slit width is a
    // few dozen simulation cells, comparable to the wavelength of a drop
    // ring, which is where diffraction shows best.
    const float wallHeight = kBaseHeight + kHeightScale * 1.6f;
    const float halfThickness = 0.06f;
    const float slitCenter = 0.35f;
    const float slitHalfWidth = 0.12f;

    m_boxes = {
        // Left segment, from the table edge to the left slit.
        {-kExtent, -halfThickness, -slitCenter - slitHalfWidth, halfThickness, wallHeight},
        // Center segment between the two slits.
        {-slitCenter + slitHalfWidth, -halfThickness, slitCenter - slitHalfWidth, halfThickness, wallHeight},
        // Right segment, from the right slit to the table edge.
        {slitCenter + slitHalfWidth, -halfThickness, kExtent, halfThickness, wallHeight},
    };

    // Stamp every box into the simulation mask. World to uv inverts the
    // mapping in the water vertex shader: u = (x / extent + 1) / 2 and
    // v = (1 - z / extent) / 2, so the z axis flips.
    for (const ObstacleBox& box : m_boxes)
    {
        const float u0 = (box.minX / kExtent + 1.0f) * 0.5f;
        const float u1 = (box.maxX / kExtent + 1.0f) * 0.5f;
        const float v0 = (1.0f - box.maxZ / kExtent) * 0.5f;
        const float v1 = (1.0f - box.minZ / kExtent) * 0.5f;
        m_sim->addBoxObstacle(u0, v0, u1, v1);
    }
}

// Members are destroyed in reverse declaration order, and m_window is declared
// first, so every GL owning resource is released while the context still
// exists. Defined here because the header only forward declares the types.
Application::~Application() = default;

void Application::createScreenTargets(int width, int height)
{
    m_sceneColor = std::make_unique<Texture2D>(width, height, GL_RGBA16F);
    m_tableColor = std::make_unique<Texture2D>(width, height, GL_RGBA16F);
    m_sceneFbo = std::make_unique<Framebuffer>();
    m_sceneFbo->attachColor(*m_sceneColor);
    m_sceneFbo->attachDepth(width, height);
    m_bloom = std::make_unique<BloomPass>(width, height);
}

bool Application::cursorToWater(double px, double py, float& outU, float& outV) const
{
    // Camera basis.
    const Vec3 forward = (kCameraTarget - kCameraEye).normalized();
    const Vec3 right = forward.cross(kCameraUp).normalized();
    const Vec3 up = right.cross(forward);

    // Ray through the pixel.
    const float aspect = static_cast<float>(m_width) / static_cast<float>(m_height);
    const float tanHalf = std::tan(kFovYRadians * 0.5f);
    const float ndcX = 2.0f * static_cast<float>(px) / static_cast<float>(m_width) - 1.0f;
    const float ndcY = 1.0f - 2.0f * static_cast<float>(py) / static_cast<float>(m_height);
    const Vec3 dir = (forward
                      + right * (ndcX * tanHalf * aspect)
                      + up * (ndcY * tanHalf)).normalized();

    // Intersect with the water rest plane.
    if (std::abs(dir.y) < 1e-6f)
    {
        return false;
    }
    const float t = (kBaseHeight - kCameraEye.y) / dir.y;
    if (t <= 0.0f)
    {
        return false;
    }
    const Vec3 hit = kCameraEye + dir * t;

    // World to simulation uv, inverting the mapping in the vertex shader:
    // world x = (2u - 1) * extent, world z = (1 - 2v) * extent.
    const float u = (hit.x / kExtent + 1.0f) * 0.5f;
    const float v = (1.0f - hit.z / kExtent) * 0.5f;
    if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f)
    {
        return false;
    }
    outU = u;
    outV = v;
    return true;
}

void Application::handleMouse()
{
    double x = 0.0;
    double y = 0.0;
    m_window->cursorPos(x, y);

    const bool pressed = m_window->leftMouseDown();

    if (pressed)
    {
        float u = 0.0f;
        float v = 0.0f;
        if (cursorToWater(x, y, u, v))
        {
            if (!m_wasPressed)
            {
                // Fresh press: a single stronger dip, a finger touching down.
                m_sim->addDrop(u, v, 7.0f, -0.85f);
            }
            else
            {
                // Dragging: a wake proportional to the cursor speed, so slow
                // movement barely disturbs the surface.
                const double dx = x - m_lastMouseX;
                const double dy = y - m_lastMouseY;
                const float speed = static_cast<float>(
                    std::sqrt(dx * dx + dy * dy)) / static_cast<float>(m_height);
                if (speed > 0.0f)
                {
                    const float amount = -std::clamp(speed * 30.0f, 0.05f, 0.7f);
                    m_sim->addDrop(u, v, 5.0f, amount);
                }
            }
        }
    }

    m_lastMouseX = x;
    m_lastMouseY = y;
    m_wasPressed = pressed;
}

void Application::renderFrame(float time)
{
    const float aspect = static_cast<float>(m_width) / static_cast<float>(m_height);
    const Mat4 proj = Mat4::perspective(kFovYRadians, aspect, 0.05f, 20.0f);
    const Mat4 view = Mat4::lookAt(kCameraEye, kCameraTarget, kCameraUp);
    const Mat4 viewProj = proj * view;

    // Table into the HDR scene target, depth on.
    m_sceneFbo->bind(m_width, m_height);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    m_table->render(viewProj.m);
    m_boxRenderer->render(viewProj.m, m_boxes);

    // Snapshot the table pass so the water shader can refract it while the
    // scene target is still bound for writing.
    glCopyImageSubData(m_sceneColor->id(), GL_TEXTURE_2D, 0, 0, 0, 0,
                       m_tableColor->id(), GL_TEXTURE_2D, 0, 0, 0, 0,
                       m_width, m_height, 1);

    // Displaced water mesh on top of the table.
    m_mesh->render(m_sim->heightTexture(), m_sim->obstacleTexture(),
                   m_sim->width(), *m_tableColor,
                   viewProj.m, kCameraEye,
                   m_width, m_height, kBaseHeight, kHeightScale, time);

    glDisable(GL_DEPTH_TEST);

    // Bloom from the HDR scene, then composite to the default framebuffer.
    m_bloom->process(*m_sceneColor, *m_quad);

    Framebuffer::bindDefault(m_width, m_height);
    m_composite->use();
    m_sceneColor->bindUnit(0);
    m_bloom->result().bindUnit(1);
    m_composite->setInt("uHdr", 0);
    m_composite->setInt("uBloom", 1);
    m_composite->setFloat("uBloomIntensity", 0.6f);
    m_quad->draw();
}

int Application::run()
{
    double previous = m_window->time();

    while (!m_window->shouldClose())
    {
        m_window->pollEvents();

        if (m_window->escapePressed())
        {
            break;
        }

        if (m_window->consumeResize())
        {
            m_window->framebufferSize(m_width, m_height);
            createScreenTargets(m_width, m_height);
        }

        const double now = m_window->time();
        const float dt = static_cast<float>(std::min(now - previous, 0.05));
        previous = now;

        handleMouse();
        m_sim->step(dt);
        renderFrame(static_cast<float>(now));

        m_window->swapBuffers();
    }

    return 0;
}
