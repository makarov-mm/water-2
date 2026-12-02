#include "platform/Win32Window.hpp"

#include <glad/gl.h>

#include <cstdlib>
#include <print>

namespace
{
    // WGL tokens for modern context creation. Declared here to avoid pulling in
    // wglext.h.
    constexpr int kContextMajorVersionArb = 0x2091;
    constexpr int kContextMinorVersionArb = 0x2092;
    constexpr int kContextProfileMaskArb  = 0x9126;
    constexpr int kContextCoreProfileBit  = 0x00000001;

    using PfnWglCreateContextAttribsArb = HGLRC(WINAPI*)(HDC, HGLRC, const int*);

    const char* kClassName = "RealtimeWaterWindowClass";
}

Win32Window::Win32Window(int width, int height, const char* title)
    : m_width(width), m_height(height), m_start(std::chrono::steady_clock::now())
{
    HINSTANCE instance = GetModuleHandle(nullptr);

    const WNDCLASSA wc{
        .style = CS_OWNDC,
        .lpfnWndProc = wndProc,
        .hInstance = instance,
        .hCursor = LoadCursor(nullptr, IDC_ARROW),
        .lpszClassName = kClassName,
    };
    RegisterClassA(&wc);

    // Adjust so the client area matches the requested size.
    RECT rect = {0, 0, width, height};
    const DWORD style = WS_OVERLAPPEDWINDOW;
    AdjustWindowRect(&rect, style, FALSE);

    m_hwnd = CreateWindowExA(
        0, kClassName, title, style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, instance, this);

    if (m_hwnd == nullptr)
    {
        std::println(stderr, "Failed to create window");
        std::exit(EXIT_FAILURE);
    }

    m_hdc = GetDC(m_hwnd);
    createContext();

    ShowWindow(m_hwnd, SW_SHOW);
    UpdateWindow(m_hwnd);
}

Win32Window::~Win32Window()
{
    if (m_context != nullptr)
    {
        wglMakeCurrent(nullptr, nullptr);
        wglDeleteContext(m_context);
    }
    if (m_hdc != nullptr)
    {
        ReleaseDC(m_hwnd, m_hdc);
    }
    if (m_hwnd != nullptr)
    {
        DestroyWindow(m_hwnd);
    }
    UnregisterClassA(kClassName, GetModuleHandle(nullptr));
}

void Win32Window::createContext()
{
    const PIXELFORMATDESCRIPTOR pfd{
        .nSize = sizeof(PIXELFORMATDESCRIPTOR),
        .nVersion = 1,
        .dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
        .iPixelType = PFD_TYPE_RGBA,
        .cColorBits = 32,
        .cDepthBits = 24,
        .cStencilBits = 8,
        .iLayerType = PFD_MAIN_PLANE,
    };

    const int pixelFormat = ChoosePixelFormat(m_hdc, &pfd);
    if (pixelFormat == 0 || !SetPixelFormat(m_hdc, pixelFormat, &pfd))
    {
        std::println(stderr, "Failed to set pixel format");
        std::exit(EXIT_FAILURE);
    }

    // A legacy context is created first so wglGetProcAddress can resolve the
    // modern context creation entry point.
    HGLRC legacy = wglCreateContext(m_hdc);
    wglMakeCurrent(m_hdc, legacy);

    const PROC proc = wglGetProcAddress("wglCreateContextAttribsARB");
    const auto address = reinterpret_cast<INT_PTR>(proc);
    if (address < -1 || address > 3)
    {
        auto createAttribs = reinterpret_cast<PfnWglCreateContextAttribsArb>(proc);
        const int attribs[] = {
            kContextMajorVersionArb, 4,
            kContextMinorVersionArb, 5,
            kContextProfileMaskArb,  kContextCoreProfileBit,
            0
        };

        HGLRC core = createAttribs(m_hdc, nullptr, attribs);
        if (core != nullptr)
        {
            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(legacy);
            wglMakeCurrent(m_hdc, core);
            m_context = core;
        }
        else
        {
            m_context = legacy;
        }
    }
    else
    {
        m_context = legacy;
    }

    if (!LoadOpenGLFunctions())
    {
        std::println(stderr, "Failed to load required OpenGL 4.5 functions");
        std::exit(EXIT_FAILURE);
    }
}

LRESULT CALLBACK Win32Window::wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_NCCREATE)
    {
        auto* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
        SetWindowLongPtr(hwnd, GWLP_USERDATA,
                         reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }

    auto* self = reinterpret_cast<Win32Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    if (self == nullptr)
    {
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }

    switch (msg)
    {
    case WM_SIZE:
    {
        const int w = LOWORD(lParam);
        const int h = HIWORD(lParam);
        if (w > 0 && h > 0)
        {
            self->m_width = w;
            self->m_height = h;
            self->m_resized = true;
        }
        return 0;
    }
    case WM_CLOSE:
    case WM_DESTROY:
        self->m_shouldClose = true;
        return 0;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
}

void Win32Window::pollEvents()
{
    MSG msg;
    while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

void Win32Window::swapBuffers()
{
    SwapBuffers(m_hdc);
}

void Win32Window::framebufferSize(int& width, int& height) const
{
    width = m_width;
    height = m_height;
}

bool Win32Window::consumeResize()
{
    const bool was = m_resized;
    m_resized = false;
    return was;
}

void Win32Window::cursorPos(double& x, double& y) const
{
    POINT p;
    GetCursorPos(&p);
    ScreenToClient(m_hwnd, &p);
    x = static_cast<double>(p.x);
    y = static_cast<double>(p.y);
}

bool Win32Window::leftMouseDown() const
{
    return (GetKeyState(VK_LBUTTON) & 0x8000) != 0;
}

bool Win32Window::escapePressed() const
{
    return (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
}

double Win32Window::time() const
{
    const auto elapsed = std::chrono::steady_clock::now() - m_start;
    return std::chrono::duration<double>(elapsed).count();
}
