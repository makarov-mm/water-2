#pragma once

#include <glad/gl.h>

class Texture2D;

// A framebuffer with a single color attachment. Used for the offscreen HDR
// targets in the render chain (scene, bloom buffers).
class Framebuffer
{
public:
    Framebuffer();
    ~Framebuffer();

    Framebuffer(const Framebuffer&) = delete;
    Framebuffer& operator=(const Framebuffer&) = delete;

    // Attaches the given texture as color attachment 0.
    void attachColor(const Texture2D& texture) const;

    // Creates and attaches a depth renderbuffer of the given size. Replaces a
    // previously attached one, which is used on window resize.
    void attachDepth(int width, int height);

    // Binds this framebuffer and sets the viewport to the given size.
    void bind(int width, int height) const;

    static void bindDefault(int width, int height);

private:
    GLuint m_id = 0;
    GLuint m_depthRb = 0;
};
