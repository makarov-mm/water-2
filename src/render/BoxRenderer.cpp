#include "render/BoxRenderer.hpp"

#include "gl/Shader.hpp"

BoxRenderer::BoxRenderer()
{
    m_shader = std::make_unique<Shader>("render/box.vert", "render/box.frag");
    // The vertex shader emits the cube from gl_VertexID, so an empty vertex
    // array is enough.
    glCreateVertexArrays(1, &m_vao);
}

BoxRenderer::~BoxRenderer()
{
    if (m_vao != 0)
    {
        glDeleteVertexArrays(1, &m_vao);
    }
}

void BoxRenderer::render(std::span<const float, 16> viewProj,
                         std::span<const ObstacleBox> boxes) const
{
    if (boxes.empty())
    {
        return;
    }

    m_shader->use();
    m_shader->setMat4("uViewProj", viewProj);
    glBindVertexArray(m_vao);

    for (const ObstacleBox& box : boxes)
    {
        m_shader->setVec3("uMin", box.minX, 0.0f, box.minZ);
        m_shader->setVec3("uMax", box.maxX, box.height, box.maxZ);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    glBindVertexArray(0);
}
