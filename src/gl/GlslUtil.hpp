#pragma once

#include <glad/gl.h>

#include <span>
#include <string>
#include <string_view>

// Small helpers shared by Shader and ComputeShader. Reads a GLSL file from the
// SHADER_DIR tree, prepends the version line, and compiles it.
namespace glsl
{
    // Reads a file and returns its full contents. Aborts on failure.
    std::string readFile(const std::string& path);

    // Builds final source as version line plus body, compiles, and returns
    // the shader object. Aborts with a printed log on error.
    GLuint compile(GLenum stage, std::string_view relativePath);

    // Links the given shader objects into a program and returns it.
    GLuint link(std::span<const GLuint> shaders);
}
