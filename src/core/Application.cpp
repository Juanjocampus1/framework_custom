#include "../include/Application.h"
#include <iostream>

namespace DesktopFramework {

Application::Application(const std::string& appName)
    : m_appName(appName), m_running(false) {
}

Application::~Application() {
    if (m_window) {
        m_window->Destroy();
    }
}

bool Application::Initialize(int width, int height) {
    std::cout << "Initializing " << m_appName << "..." << std::endl;
    
    // Crear la ventana
    WindowProperties props(m_appName, width, height);
    m_window = std::make_unique<Window>(props);
    
    if (!m_window->Create()) {
        std::cerr << "Failed to create window!" << std::endl;
        return false;
    }
    
    // Crear el renderer
    m_renderer = std::make_unique<Renderer>(m_window.get());
    
    if (!m_renderer->Initialize()) {
        std::cerr << "Failed to initialize renderer!" << std::endl;
        return false;
    }
    
    // Configurar callbacks
    m_window->SetCloseCallback([this]() {
        this->Quit();
    });
    
    m_window->SetResizeCallback([this](int w, int h) {
        std::cout << "Window resized: " << w << "x" << h << std::endl;
    });
    
    m_window->Show();
    
    std::cout << "Application initialized successfully!" << std::endl;
    return true;
}

void Application::Run() {
    m_running = true;
    
    std::cout << "Starting main loop..." << std::endl;
    
    while (m_running) {
        ProcessEvents();
        
        // Renderizar
        m_renderer->Clear();
        m_renderer->Render();
        m_renderer->Present();
        
        // Sleep brevemente para no consumir 100% CPU
#ifdef _WIN32
        Sleep(1);
#else
        usleep(1000);
#endif
    }
    
    std::cout << "Main loop ended." << std::endl;
}

void Application::Quit() {
    std::cout << "Quitting application..." << std::endl;
    m_running = false;
}

bool Application::LoadHTML(const std::string& htmlPath) {
    // TODO: Leer archivo
    std::cout << "Loading HTML from: " << htmlPath << std::endl;
    return false;
}

bool Application::LoadHTMLString(const std::string& htmlContent) {
    std::cout << "Loading HTML string..." << std::endl;
    return m_renderer->LoadHTML(htmlContent);
}

bool Application::LoadCSS(const std::string& cssPath) {
    // TODO: Leer archivo
    std::cout << "Loading CSS from: " << cssPath << std::endl;
    return false;
}

void Application::ExecuteJS(const std::string& jsCode) {
    std::cout << "Executing JavaScript: " << jsCode << std::endl;
    // TODO: Implementar JS engine
}

void Application::ProcessEvents() {
#ifdef _WIN32
    MSG msg;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            Quit();
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
#elif defined(__linux__)
    // TODO: Procesar eventos X11
#endif
}

} // namespace DesktopFramework
