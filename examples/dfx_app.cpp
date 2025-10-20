#include "../include/Application.h"
#include "../include/UIBuilder.h"
#include <iostream>

using namespace DesktopFramework;

int main() {
    std::cout << "=== Desktop Framework - DFX File Example ===" << std::endl;
    
    Application app("DFX Demo");
    
    if (!app.Initialize(1200, 800)) {
        std::cerr << "Failed to initialize!" << std::endl;
        return 1;
    }
    
    // Cargar archivo .dfx
    DFXParser parser;
    if (!parser.ParseFile("examples/demo.dfx")) {
        std::cerr << "Failed to load DFX file!" << std::endl;
        return 1;
    }
    
    // Obtener HTML y CSS del archivo
    std::string html = parser.GetHTML();
    std::string css = parser.GetCSS();
    
    std::cout << "Loaded DFX file successfully!" << std::endl;
    std::cout << "HTML size: " << html.size() << " bytes" << std::endl;
    std::cout << "CSS size: " << css.size() << " bytes" << std::endl;
    
    // Cargar en la aplicación
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "DFX demo running..." << std::endl;
    std::cout << "Note: JavaScript functionality will be available once JS engine is integrated." << std::endl;
    
    app.Run();
    
    return 0;
}
