#pragma once

#include <string>
#include <functional>

#ifdef _WIN32
    #include <windows.h>
#elif defined(__linux__)
    #include <X11/Xlib.h>
#elif defined(__APPLE__)
    // macOS headers
#endif

namespace DesktopFramework {

struct WindowProperties {
    std::string title;
    int width;
    int height;
    bool resizable;
    bool fullscreen;
    
    WindowProperties(const std::string& t = "Desktop App", 
                    int w = 1280, 
                    int h = 720,
                    bool r = true,
                    bool f = false)
        : title(t), width(w), height(h), resizable(r), fullscreen(f) {}
};

class Window {
public:
    Window(const WindowProperties& props);
    ~Window();

    bool Create();
    void Destroy();
    void Show();
    void Hide();
    void SetTitle(const std::string& title);
    
    int GetWidth() const { return m_properties.width; }
    int GetHeight() const { return m_properties.height; }
    
    void* GetNativeWindow() const { return m_nativeWindow; }
    
    // Callbacks
    using ResizeCallback = std::function<void(int, int)>;
    using CloseCallback = std::function<void()>;
    
    void SetResizeCallback(ResizeCallback callback) { m_resizeCallback = callback; }
    void SetCloseCallback(CloseCallback callback) { m_closeCallback = callback; }
    
    void OnResize(int width, int height);
    void OnClose();

private:
    WindowProperties m_properties;
    void* m_nativeWindow;
    
    ResizeCallback m_resizeCallback;
    CloseCallback m_closeCallback;
    
#ifdef _WIN32
    HWND m_hwnd;
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
#elif defined(__linux__)
    Display* m_display;
    ::Window m_xwindow;
#endif
};

} // namespace DesktopFramework
