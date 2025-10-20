#include "../include/Application.h"
#include <iostream>

using namespace DesktopFramework;

int main(int argc, char* argv[]) {
    std::cout << "=== Desktop Framework - Basic Example ===" << std::endl;
    
    // Crear la aplicación
    Application app("Basic Window Example");
    
    // Inicializar con una ventana de 800x600
    if (!app.Initialize(800, 600)) {
        std::cerr << "Failed to initialize application!" << std::endl;
        return 1;
    }
    
    // HTML básico
    std::string html = R"(
        <html>
            <body>
                <h1>Hello Desktop Framework!</h1>
                <p>This is a basic example.</p>
                <div>
                    <span>Inline text </span>
                    <span>with multiple spans</span>
                </div>
            </body>
        </html>
    )";
    
    // CSS básico
    std::string css = R"(
        body {
            background-color: #f0f0f0;
            margin: 20px;
            padding: 10px;
        }
        
        h1 {
            color: #333333;
            font-size: 32px;
            margin-bottom: 10px;
        }
        
        p {
            color: #666666;
            font-size: 16px;
            margin: 10px 0;
        }
        
        div {
            background-color: #ffffff;
            padding: 15px;
            margin: 10px 0;
            border-width: 2px;
            border-color: #cccccc;
        }
    )";
    
    // Cargar contenido
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "Starting application..." << std::endl;
    std::cout << "Press Ctrl+C or close the window to exit." << std::endl;
    
    // Ejecutar la aplicación
    app.Run();
    
    std::cout << "Application closed." << std::endl;
    return 0;
}
