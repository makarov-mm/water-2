#include "gl/ComputeShader.hpp"

#include "gl/GlslUtil.hpp"

#include <array>

namespace
{
    constexpr int kLocalSize = 16;
}

ComputeShader::ComputeShader(std::string_view path)
{
    const GLuint cs = glsl::compile(GL_COMPUTE_SHADER, path);
    m_program = glsl::link(std::array{cs});
}

ComputeShader::~ComputeShader()
{
    if (m_program != 0)
    {
        glDeleteProgram(m_program);
    }
}

void ComputeShader::use() const
{
    glUseProgram(m_program);
}

void ComputeShader::dispatch(int width, int height) const
{
    const GLuint groupsX = static_cast<GLuint>((width + kLocalSize - 1) / kLocalSize);
    const GLuint groupsY = static_cast<GLuint>((height + kLocalSize - 1) / kLocalSize);
    glDispatchCompute(groupsX, groupsY, 1);
    glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_FETCH_BARRIER_BIT);
}

void ComputeShader::setInt(const char* name, int value) const
{
    glUniform1i(glGetUniformLocation(m_program, name), value);
}

void ComputeShader::setFloat(const char* name, float value) const
{
    glUniform1f(glGetUniformLocation(m_program, name), value);
}

void ComputeShader::setVec2(const char* name, float x, float y) const
{
    glUniform2f(glGetUniformLocation(m_program, name), x, y);
}

void ComputeShader::setVec4(const char* name, float x, float y, float z, float w) const
{
    glUniform4f(glGetUniformLocation(m_program, name), x, y, z, w);
}
