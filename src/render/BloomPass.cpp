#include "render/BloomPass.hpp"

#include "gl/Framebuffer.hpp"
#include "gl/Shader.hpp"
#include "gl/ScreenQuad.hpp"
#include "gl/Texture2D.hpp"

BloomPass::BloomPass(int width, int height)
    : m_width(width / 2), m_height(height / 2)
{
    m_bufferA = std::make_unique<Texture2D>(m_width, m_height, GL_RGBA16F);
    m_bufferB = std::make_unique<Texture2D>(m_width, m_height, GL_RGBA16F);
    m_fbo = std::make_unique<Framebuffer>();

    m_bright = std::make_unique<Shader>("render/fullscreen.vert", "render/bright.frag");
    m_blur   = std::make_unique<Shader>("render/fullscreen.vert", "render/blur.frag");
}

BloomPass::~BloomPass() = default;

void BloomPass::process(const Texture2D& hdr, const ScreenQuad& quad)
{
    // Bright pass from full resolution HDR into half resolution buffer A.
    m_fbo->attachColor(*m_bufferA);
    m_fbo->bind(m_width, m_height);
    m_bright->use();
    hdr.bindUnit(0);
    m_bright->setInt("uHdr", 0);
    m_bright->setFloat("uThreshold", 1.0f);
    m_bright->setFloat("uKnee", 0.6f);
    quad.draw();

    // Ping pong blur. Horizontal reads A writes B, vertical reads B writes A,
    // so the result always ends up in buffer A.
    const float texelX = 1.0f / static_cast<float>(m_width);
    const float texelY = 1.0f / static_cast<float>(m_height);
    m_blur->use();
    m_blur->setInt("uImage", 0);

    for (int i = 0; i < kIterations; ++i)
    {
        // Horizontal.
        m_fbo->attachColor(*m_bufferB);
        m_fbo->bind(m_width, m_height);
        m_bufferA->bindUnit(0);
        m_blur->setVec2("uDirection", texelX, 0.0f);
        quad.draw();

        // Vertical.
        m_fbo->attachColor(*m_bufferA);
        m_fbo->bind(m_width, m_height);
        m_bufferB->bindUnit(0);
        m_blur->setVec2("uDirection", 0.0f, texelY);
        quad.draw();
    }
}

const Texture2D& BloomPass::result() const
{
    return *m_bufferA;
}
