#pragma once

#include <glad/gl.h>

#include <span>
#include <string_view>

// A linked vertex plus fragment program. Shader source files do not carry a
// version directive. This class prepends "#version 450 core" before compiling.
class Shader
{
public:
    Shader(std::string_view vertPath, std::string_view fragPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;

    void setInt(const char* name, int value) const;
    void setFloat(const char* name, float value) const;
    void setVec2(const char* name, float x, float y) const;
    void setVec3(const char* name, float x, float y, float z) const;
    void setVec4(const char* name, float x, float y, float z, float w) const;
    void setMat4(const char* name, std::span<const float, 16> columnMajor) const;

private:
    GLuint m_program = 0;
};
