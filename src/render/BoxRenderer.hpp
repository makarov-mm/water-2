#pragma once

#include <glad/gl.h>

#include <memory>
#include <span>
#include <vector>

class Shader;

// An axis aligned obstacle box on the table, in world coordinates. The box
// stands on the y = 0 plane and rises to height.
struct ObstacleBox
{
    float minX = 0.0f;
    float minZ = 0.0f;
    float maxX = 0.0f;
    float maxZ = 0.0f;
    float height = 0.0f;
};

// Draws the obstacle boxes with depth writes, so the water mesh rendered
// afterwards is occluded correctly where a box rises above the surface.
class BoxRenderer
{
public:
    BoxRenderer();
    ~BoxRenderer();

    BoxRenderer(const BoxRenderer&) = delete;
    BoxRenderer& operator=(const BoxRenderer&) = delete;

    void render(std::span<const float, 16> viewProj,
                std::span<const ObstacleBox> boxes) const;

private:
    std::unique_ptr<Shader> m_shader;
    GLuint m_vao = 0;
};
