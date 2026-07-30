#pragma once

#include <glad/gl.h>

#include <memory>
#include <span>

class Shader;

// Draws the checkerboard table as a single textured quad on the y = 0 plane.
// The water mesh is rendered on top of it afterwards.
class TableRenderer
{
public:
    TableRenderer();
    ~TableRenderer();

    TableRenderer(const TableRenderer&) = delete;
    TableRenderer& operator=(const TableRenderer&) = delete;

    void render(std::span<const float, 16> viewProj) const;

private:
    std::unique_ptr<Shader> m_shader;
    GLuint m_vao = 0;
};
