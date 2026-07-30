#pragma once

#include <glad/gl.h>

#include <string_view>

// A single compute program. Local size is fixed at 16x16 across the project,
// so dispatch() only needs the grid dimensions in pixels.
class ComputeShader
{
public:
    explicit ComputeShader(std::string_view path);
    ~ComputeShader();

    ComputeShader(const ComputeShader&) = delete;
    ComputeShader& operator=(const ComputeShader&) = delete;

    void use() const;

    // Dispatches enough 16x16 work groups to cover a width by height grid and
    // issues an image memory barrier so the result is visible to the next pass.
    void dispatch(int width, int height) const;

    void setInt(const char* name, int value) const;
    void setFloat(const char* name, float value) const;
    void setVec2(const char* name, float x, float y) const;
    void setVec4(const char* name, float x, float y, float z, float w) const;

private:
    GLuint m_program = 0;
};
