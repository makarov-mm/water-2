#include "render/WaterMesh.hpp"

#include "gl/Shader.hpp"
#include "gl/Texture2D.hpp"
#include <vector>

WaterMesh::WaterMesh(int resolution)
{
    m_shader = std::make_unique<Shader>("render/water_mesh.vert",
                                        "render/water_mesh.frag");

    // Vertices: a (resolution + 1) squared grid of uv coordinates in 0..1.
    // The vertex shader maps them to world space and displaces by the height.
    const int n = resolution;
    std::vector<float> vertices;
    vertices.reserve(static_cast<size_t>(n + 1) * (n + 1) * 2);
    for (int j = 0; j <= n; ++j)
    {
        for (int i = 0; i <= n; ++i)
        {
            vertices.push_back(static_cast<float>(i) / static_cast<float>(n));
            vertices.push_back(static_cast<float>(j) / static_cast<float>(n));
        }
    }

    std::vector<GLuint> indices;
    indices.reserve(static_cast<size_t>(n) * n * 6);
    for (int j = 0; j < n; ++j)
    {
        for (int i = 0; i < n; ++i)
        {
            const GLuint a = static_cast<GLuint>(j * (n + 1) + i);
            const GLuint b = a + 1;
            const GLuint c = a + static_cast<GLuint>(n + 1);
            const GLuint d = c + 1;
            indices.push_back(a); indices.push_back(c); indices.push_back(b);
            indices.push_back(b); indices.push_back(c); indices.push_back(d);
        }
    }
    m_indexCount = static_cast<GLsizei>(indices.size());

    glCreateBuffers(1, &m_vbo);
    glNamedBufferStorage(m_vbo,
                         static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
                         vertices.data(), 0);
    glCreateBuffers(1, &m_ibo);
    glNamedBufferStorage(m_ibo,
                         static_cast<GLsizeiptr>(indices.size() * sizeof(GLuint)),
                         indices.data(), 0);

    glCreateVertexArrays(1, &m_vao);
    glVertexArrayVertexBuffer(m_vao, 0, m_vbo, 0, 2 * sizeof(float));
    glEnableVertexArrayAttrib(m_vao, 0);
    glVertexArrayAttribFormat(m_vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(m_vao, 0, 0);
    glVertexArrayElementBuffer(m_vao, m_ibo);
}

WaterMesh::~WaterMesh()
{
    if (m_vao != 0)
    {
        glDeleteVertexArrays(1, &m_vao);
    }
    if (m_vbo != 0)
    {
        glDeleteBuffers(1, &m_vbo);
    }
    if (m_ibo != 0)
    {
        glDeleteBuffers(1, &m_ibo);
    }
}

void WaterMesh::render(const Texture2D& heightField,
                       const Texture2D& obstacleMask,
                       int simSize,
                       const Texture2D& tableColor,
                       std::span<const float, 16> viewProj,
                       const Vec3& cameraPos,
                       int screenWidth, int screenHeight,
                       float baseHeight,
                       float heightScale,
                       float time) const
{
    m_shader->use();

    heightField.bindUnit(0);
    tableColor.bindUnit(1);
    obstacleMask.bindUnit(2);

    m_shader->setInt("uHeight", 0);
    m_shader->setInt("uTable", 1);
    m_shader->setInt("uObstacle", 2);

    m_shader->setMat4("uViewProj", viewProj);
    m_shader->setFloat("uBaseHeight", baseHeight);
    m_shader->setFloat("uHeightScale", heightScale);
    m_shader->setFloat("uTime", time);
    m_shader->setVec2("uResolution",
                      static_cast<float>(screenWidth),
                      static_cast<float>(screenHeight));
    const float texel = 1.0f / static_cast<float>(simSize);
    m_shader->setVec2("uTexelSim", texel, texel);
    m_shader->setVec3("uCameraPos", cameraPos.x, cameraPos.y, cameraPos.z);

    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}
