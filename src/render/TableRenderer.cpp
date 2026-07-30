#include "render/TableRenderer.hpp"

#include "gl/Shader.hpp"

TableRenderer::TableRenderer()
{
    m_shader = std::make_unique<Shader>("render/table.vert", "render/table.frag");
    // The vertex shader emits the quad corners from gl_VertexID, so an empty
    // vertex array is enough.
    glCreateVertexArrays(1, &m_vao);
}

TableRenderer::~TableRenderer()
{
    if (m_vao != 0)
    {
        glDeleteVertexArrays(1, &m_vao);
    }
}

void TableRenderer::render(std::span<const float, 16> viewProj) const
{
    m_shader->use();
    m_shader->setMat4("uViewProj", viewProj);
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}
