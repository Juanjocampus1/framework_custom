#pragma once

#include <string>
#include <memory>
#include "Window.h"
#include "Renderer.h"

namespace DesktopFramework {

class Application {
public:
    Application(const std::string& appName);
    ~Application();

    // Inicializar la aplicación
    bool Initialize(int width, int height);
    
    // Ejecutar el loop principal
    void Run();
    
    // Cerrar la aplicación
    void Quit();
    
    // Cargar HTML desde archivo
    bool LoadHTML(const std::string& htmlPath);
    
    // Cargar HTML desde string
    bool LoadHTMLString(const std::string& htmlContent);
    
    // Cargar CSS desde archivo
    bool LoadCSS(const std::string& cssPath);
    
    // Ejecutar JavaScript
    void ExecuteJS(const std::string& jsCode);
    
    // Obtener la ventana
    Window* GetWindow() const { return m_window.get(); }
    
    // Obtener el renderer
    Renderer* GetRenderer() const { return m_renderer.get(); }
    
    // Estado de la aplicación
    bool IsRunning() const { return m_running; }

private:
    std::string m_appName;
    std::unique_ptr<Window> m_window;
    std::unique_ptr<Renderer> m_renderer;
    bool m_running;
    
    void ProcessEvents();
};

} // namespace DesktopFramework
