#pragma once

#include <glad/gl.h>

// A single fullscreen triangle. The vertex shader generates its own positions
// from gl_VertexID, so this only needs an empty vertex array to draw.
class ScreenQuad
{
public:
    ScreenQuad();
    ~ScreenQuad();

    ScreenQuad(const ScreenQuad&) = delete;
    ScreenQuad& operator=(const ScreenQuad&) = delete;

    void draw() const;

private:
    GLuint m_vao = 0;
};
