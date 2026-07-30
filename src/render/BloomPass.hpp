#pragma once

#include <memory>

class Shader;
class ScreenQuad;
class Framebuffer;
class Texture2D;

// Produces a bloom texture from an HDR input. It extracts bright pixels at half
// resolution and blurs them with a few separable Gaussian iterations. The
// result is the glow that turns the emissive water into neon.
class BloomPass
{
public:
    BloomPass(int width, int height);
    ~BloomPass();

    BloomPass(const BloomPass&) = delete;
    BloomPass& operator=(const BloomPass&) = delete;

    // Runs the bright pass and blur chain on the given HDR texture.
    void process(const Texture2D& hdr, const ScreenQuad& quad);

    // The blurred bloom result, valid after process().
    [[nodiscard]] const Texture2D& result() const;

private:
    int m_width = 0;
    int m_height = 0;

    std::unique_ptr<Texture2D> m_bufferA;
    std::unique_ptr<Texture2D> m_bufferB;
    std::unique_ptr<Framebuffer> m_fbo;

    std::unique_ptr<Shader> m_bright;
    std::unique_ptr<Shader> m_blur;

    static constexpr int kIterations = 5;
};
