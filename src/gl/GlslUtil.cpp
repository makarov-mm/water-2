#include "gl/GlslUtil.hpp"

#include <cstdlib>
#include <format>
#include <fstream>
#include <print>
#include <sstream>

#ifndef SHADER_DIR
#define SHADER_DIR "shaders"
#endif

namespace glsl
{
    std::string readFile(const std::string& path)
    {
        std::ifstream file(path, std::ios::in | std::ios::binary);
        if (!file)
        {
            std::println(stderr, "Failed to open shader file: {}", path);
            std::exit(EXIT_FAILURE);
        }
        std::stringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    GLuint compile(GLenum stage, std::string_view relativePath)
    {
        const std::string fullPath = std::format("{}/{}", SHADER_DIR, relativePath);
        const std::string source = std::format("#version 450 core\n{}", readFile(fullPath));

        const char* cstr = source.c_str();
        GLuint shader = glCreateShader(stage);
        glShaderSource(shader, 1, &cstr, nullptr);
        glCompileShader(shader);

        GLint status = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
        if (status != GL_TRUE)
        {
            GLint length = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
            std::string log(static_cast<size_t>(length), '\0');
            glGetShaderInfoLog(shader, length, nullptr, log.data());
            std::println(stderr, "Compile error in {}:\n{}", relativePath, log);
            std::exit(EXIT_FAILURE);
        }
        return shader;
    }

    GLuint link(std::span<const GLuint> shaders)
    {
        GLuint program = glCreateProgram();
        for (GLuint s : shaders)
        {
            glAttachShader(program, s);
        }
        glLinkProgram(program);

        GLint status = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &status);
        if (status != GL_TRUE)
        {
            GLint length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
            std::string log(static_cast<size_t>(length), '\0');
            glGetProgramInfoLog(program, length, nullptr, log.data());
            std::println(stderr, "Link error:\n{}", log);
            std::exit(EXIT_FAILURE);
        }

        for (GLuint s : shaders)
        {
            glDetachShader(program, s);
            glDeleteShader(s);
        }
        return program;
    }
}
