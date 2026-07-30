#include "gl/Framebuffer.hpp"

#include "gl/Texture2D.hpp"

Framebuffer::Framebuffer()
{
    glCreateFramebuffers(1, &m_id);
}

Framebuffer::~Framebuffer()
{
    if (m_depthRb != 0)
    {
        glDeleteRenderbuffers(1, &m_depthRb);
    }
    if (m_id != 0)
    {
        glDeleteFramebuffers(1, &m_id);
    }
}

void Framebuffer::attachDepth(int width, int height)
{
    if (m_depthRb != 0)
    {
        glDeleteRenderbuffers(1, &m_depthRb);
    }
    glCreateRenderbuffers(1, &m_depthRb);
    glNamedRenderbufferStorage(m_depthRb, GL_DEPTH_COMPONENT24, width, height);
    glNamedFramebufferRenderbuffer(m_id, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depthRb);
}

void Framebuffer::attachColor(const Texture2D& texture) const
{
    glNamedFramebufferTexture(m_id, GL_COLOR_ATTACHMENT0, texture.id(), 0);
    const GLenum drawBuffer = GL_COLOR_ATTACHMENT0;
    glNamedFramebufferDrawBuffers(m_id, 1, &drawBuffer);
}

void Framebuffer::bind(int width, int height) const
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_id);
    glViewport(0, 0, width, height);
}

void Framebuffer::bindDefault(int width, int height)
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, width, height);
}
