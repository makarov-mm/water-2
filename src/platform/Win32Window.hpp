#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <chrono>

// Creates a window and a core profile OpenGL 4.5 context with WGL, and exposes
// the small slice of input and timing the application needs. This replaces the
// GLFW dependency so the Visual Studio build is fully self contained.
class Win32Window
{
public:
    Win32Window(int width, int height, const char* title);
    ~Win32Window();

    Win32Window(const Win32Window&) = delete;
    Win32Window& operator=(const Win32Window&) = delete;

    // Pumps the message queue.
    void pollEvents();

    // True once the window has been asked to close.
    [[nodiscard]] bool shouldClose() const { return m_shouldClose; }

    // Presents the back buffer.
    void swapBuffers();

    void framebufferSize(int& width, int& height) const;

    // Returns true and clears the flag if the window was resized since the last
    // call.
    bool consumeResize();

    // Cursor position in client pixels, origin at the top left.
    void cursorPos(double& x, double& y) const;

    [[nodiscard]] bool leftMouseDown() const;
    [[nodiscard]] bool escapePressed() const;

    // Seconds since construction, from a monotonic clock.
    [[nodiscard]] double time() const;

private:
    void createContext();

    static LRESULT CALLBACK wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HWND  m_hwnd = nullptr;
    HDC   m_hdc = nullptr;
    HGLRC m_context = nullptr;

    int  m_width = 0;
    int  m_height = 0;
    bool m_shouldClose = false;
    bool m_resized = false;

    std::chrono::steady_clock::time_point m_start;
};
