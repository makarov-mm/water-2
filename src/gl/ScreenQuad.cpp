#include "gl/ScreenQuad.hpp"

ScreenQuad::ScreenQuad()
{
    // An empty vertex array is enough because the vertex shader emits the
    // three corner positions from gl_VertexID.
    glCreateVertexArrays(1, &m_vao);
}

ScreenQuad::~ScreenQuad()
{
    if (m_vao != 0)
    {
        glDeleteVertexArrays(1, &m_vao);
    }
}

void ScreenQuad::draw() const
{
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}
