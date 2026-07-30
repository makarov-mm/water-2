#pragma once

#include <glad/gl.h>

// A 2D texture used both as a sampled input and as an image store target.
// Filtering defaults to linear so that height field sampling reads bilinearly,
// and wrapping defaults to clamp to edge for stable boundaries.
class Texture2D
{
public:
    Texture2D(int width, int height, GLenum internalFormat,
              GLenum filter = GL_LINEAR, GLenum wrap = GL_CLAMP_TO_EDGE);
    ~Texture2D();

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;

    [[nodiscard]] GLuint id() const { return m_id; }

    // Binds this texture to a sampler unit.
    void bindUnit(GLuint unit) const;

    // Binds this texture to an image unit for load and store from compute.
    void bindImage(GLuint unit, GLenum access) const;

    // Fills the whole texture with zero.
    void clear() const;

private:
    GLuint m_id = 0;
    GLenum m_internalFormat = GL_RGBA16F;
};
