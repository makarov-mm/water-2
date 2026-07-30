#include "gl/Texture2D.hpp"

Texture2D::Texture2D(int width, int height, GLenum internalFormat,
                     GLenum filter, GLenum wrap)
    : m_internalFormat(internalFormat)
{
    glCreateTextures(GL_TEXTURE_2D, 1, &m_id);
    glTextureStorage2D(m_id, 1, internalFormat, width, height);
    glTextureParameteri(m_id, GL_TEXTURE_MIN_FILTER, static_cast<GLint>(filter));
    glTextureParameteri(m_id, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(filter));
    glTextureParameteri(m_id, GL_TEXTURE_WRAP_S, static_cast<GLint>(wrap));
    glTextureParameteri(m_id, GL_TEXTURE_WRAP_T, static_cast<GLint>(wrap));
    clear();
}

Texture2D::~Texture2D()
{
    if (m_id != 0)
    {
        glDeleteTextures(1, &m_id);
    }
}

void Texture2D::bindUnit(GLuint unit) const
{
    glBindTextureUnit(unit, m_id);
}

void Texture2D::bindImage(GLuint unit, GLenum access) const
{
    glBindImageTexture(unit, m_id, 0, GL_FALSE, 0, access, m_internalFormat);
}

void Texture2D::clear() const
{
    // Clear as float. This works for the float internal formats used here.
    const float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    glClearTexImage(m_id, 0, GL_RGBA, GL_FLOAT, zero);
}
