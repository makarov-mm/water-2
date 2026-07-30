#pragma once

#include "render/BoxRenderer.hpp"

#include <memory>
#include <vector>

class Win32Window;
class Texture2D;
class Framebuffer;
class ScreenQuad;
class Shader;
class WaveSimulation;
class TableRenderer;
class WaterMesh;
class BloomPass;

// BoxRenderer.hpp is included for ObstacleBox, which is stored by value.

// Owns the window and the per frame chain: step the wave field, render the
// table and the displaced water mesh into an HDR target, bloom, composite.
// Press and drag the left mouse button on the water to make waves.
class Application
{
public:
    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // Runs the main loop until the window is closed.
    int run();

private:
    void createScreenTargets(int width, int height);
    void createObstacles();
    void handleMouse();
    void renderFrame(float time);

    // Casts a ray from the camera through the given pixel and intersects it
    // with the water plane. Returns true and the simulation uv on a hit.
    bool cursorToWater(double px, double py, float& outU, float& outV) const;

    std::unique_ptr<Win32Window> m_window;
    int m_width = 1280;
    int m_height = 720;

    // Screen sized HDR scene target with depth, plus a copy of the table pass
    // that the water shader samples for refraction.
    std::unique_ptr<Texture2D> m_sceneColor;
    std::unique_ptr<Texture2D> m_tableColor;
    std::unique_ptr<Framebuffer> m_sceneFbo;

    std::unique_ptr<ScreenQuad> m_quad;
    std::unique_ptr<Shader> m_composite;

    std::unique_ptr<WaveSimulation> m_sim;
    std::unique_ptr<TableRenderer> m_table;
    std::unique_ptr<WaterMesh> m_mesh;
    std::unique_ptr<BoxRenderer> m_boxRenderer;
    std::unique_ptr<BloomPass> m_bloom;

    // Obstacle boxes in world coordinates. Stamped into the simulation mask
    // once at startup and drawn every frame.
    std::vector<ObstacleBox> m_boxes;

    // Mouse tracking.
    double m_lastMouseX = 0.0;
    double m_lastMouseY = 0.0;
    bool m_wasPressed = false;

    static constexpr int kGridSize = 512;
    static constexpr int kMeshResolution = 256;
    static constexpr float kExtent = 1.8f;
    static constexpr float kBaseHeight = 0.07f;
    static constexpr float kHeightScale = 0.10f;
};
