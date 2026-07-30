#include "gl/Shader.hpp"

#include "gl/GlslUtil.hpp"

#include <array>

Shader::Shader(std::string_view vertPath, std::string_view fragPath)
{
    const GLuint vert = glsl::compile(GL_VERTEX_SHADER, vertPath);
    const GLuint frag = glsl::compile(GL_FRAGMENT_SHADER, fragPath);
    m_program = glsl::link(std::array{vert, frag});
}

Shader::~Shader()
{
    if (m_program != 0)
    {
        glDeleteProgram(m_program);
    }
}

void Shader::use() const
{
    glUseProgram(m_program);
}

void Shader::setInt(const char* name, int value) const
{
    glUniform1i(glGetUniformLocation(m_program, name), value);
}

void Shader::setFloat(const char* name, float value) const
{
    glUniform1f(glGetUniformLocation(m_program, name), value);
}

void Shader::setVec2(const char* name, float x, float y) const
{
    glUniform2f(glGetUniformLocation(m_program, name), x, y);
}

void Shader::setVec3(const char* name, float x, float y, float z) const
{
    glUniform3f(glGetUniformLocation(m_program, name), x, y, z);
}

void Shader::setVec4(const char* name, float x, float y, float z, float w) const
{
    glUniform4f(glGetUniformLocation(m_program, name), x, y, z, w);
}

void Shader::setMat4(const char* name, std::span<const float, 16> columnMajor) const
{
    glUniformMatrix4fv(glGetUniformLocation(m_program, name), 1, GL_FALSE, columnMajor.data());
}
