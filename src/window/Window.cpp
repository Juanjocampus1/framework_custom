#include "../include/Window.h"
#include <iostream>
#include <map>

namespace DesktopFramework {

#ifdef _WIN32
// Mapa global para asociar HWND con instancias de Window
static std::map<HWND, Window*> g_windowMap;

LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto it = g_windowMap.find(hwnd);
    Window* window = (it != g_windowMap.end()) ? it->second : nullptr;
    
    switch (msg) {
        case WM_CLOSE:
            if (window && window->m_closeCallback) {
                window->m_closeCallback();
            }
            return 0;
            
        case WM_SIZE:
            if (window && window->m_resizeCallback) {
                int width = LOWORD(lParam);
                int height = HIWORD(lParam);
                window->m_resizeCallback(width, height);
            }
            return 0;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, msg, wParam, lParam);
}
#endif

Window::Window(const WindowProperties& props)
    : m_properties(props), m_nativeWindow(nullptr) {
#ifdef _WIN32
    m_hwnd = nullptr;
#elif defined(__linux__)
    m_display = nullptr;
    m_xwindow = 0;
#endif
}

Window::~Window() {
    Destroy();
}

bool Window::Create() {
#ifdef _WIN32
    // Registrar clase de ventana
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "DesktopFrameworkWindow";
    
    if (!RegisterClassEx(&wc)) {
        DWORD error = GetLastError();
        if (error != ERROR_CLASS_ALREADY_EXISTS) {
            std::cerr << "Failed to register window class! Error: " << error << std::endl;
            return false;
        }
    }
    
    // Calcular tamaño de ventana incluyendo bordes
    DWORD style = WS_OVERLAPPEDWINDOW;
    RECT rect = { 0, 0, m_properties.width, m_properties.height };
    AdjustWindowRect(&rect, style, FALSE);
    
    // Crear ventana
    m_hwnd = CreateWindowEx(
        0,
        "DesktopFrameworkWindow",
        m_properties.title.c_str(),
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        NULL,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    
    if (!m_hwnd) {
        std::cerr << "Failed to create window! Error: " << GetLastError() << std::endl;
        return false;
    }
    
    g_windowMap[m_hwnd] = this;
    m_nativeWindow = m_hwnd;
    
    std::cout << "Window created successfully (Win32)" << std::endl;
    return true;
    
#elif defined(__linux__)
    m_display = XOpenDisplay(NULL);
    if (!m_display) {
        std::cerr << "Failed to open X display!" << std::endl;
        return false;
    }
    
    int screen = DefaultScreen(m_display);
    m_xwindow = XCreateSimpleWindow(
        m_display,
        RootWindow(m_display, screen),
        0, 0,
        m_properties.width,
        m_properties.height,
        1,
        BlackPixel(m_display, screen),
        WhitePixel(m_display, screen)
    );
    
    XStoreName(m_display, m_xwindow, m_properties.title.c_str());
    XSelectInput(m_display, m_xwindow, ExposureMask | KeyPressMask | StructureNotifyMask);
    
    m_nativeWindow = (void*)m_xwindow;
    
    std::cout << "Window created successfully (X11)" << std::endl;
    return true;
#else
    std::cerr << "Platform not supported!" << std::endl;
    return false;
#endif
}

void Window::Destroy() {
#ifdef _WIN32
    if (m_hwnd) {
        g_windowMap.erase(m_hwnd);
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
#elif defined(__linux__)
    if (m_xwindow && m_display) {
        XDestroyWindow(m_display, m_xwindow);
        XCloseDisplay(m_display);
        m_xwindow = 0;
        m_display = nullptr;
    }
#endif
    m_nativeWindow = nullptr;
}

void Window::Show() {
#ifdef _WIN32
    if (m_hwnd) {
        ShowWindow(m_hwnd, SW_SHOW);
        UpdateWindow(m_hwnd);
    }
#elif defined(__linux__)
    if (m_xwindow && m_display) {
        XMapWindow(m_display, m_xwindow);
    }
#endif
}

void Window::Hide() {
#ifdef _WIN32
    if (m_hwnd) {
        ShowWindow(m_hwnd, SW_HIDE);
    }
#elif defined(__linux__)
    if (m_xwindow && m_display) {
        XUnmapWindow(m_display, m_xwindow);
    }
#endif
}

void Window::SetTitle(const std::string& title) {
    m_properties.title = title;
#ifdef _WIN32
    if (m_hwnd) {
        SetWindowText(m_hwnd, title.c_str());
    }
#elif defined(__linux__)
    if (m_xwindow && m_display) {
        XStoreName(m_display, m_xwindow, title.c_str());
    }
#endif
}

void Window::OnResize(int width, int height) {
    m_properties.width = width;
    m_properties.height = height;
}

void Window::OnClose() {
    // Manejar cierre
}

} // namespace DesktopFramework
