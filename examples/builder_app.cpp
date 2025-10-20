#include "../include/Application.h"
#include "../include/UIBuilder.h"
#include <iostream>

using namespace DesktopFramework;

int main() {
    std::cout << "=== Desktop Framework - UI Builder Example ===" << std::endl;
    
    Application app("UI Builder Demo");
    
    if (!app.Initialize(1000, 700)) {
        std::cerr << "Failed to initialize!" << std::endl;
        return 1;
    }
    
    // Usar UIBuilder para construir la interfaz de forma fluida
    UIBuilder builder;
    
    builder.BeginContainer("main")
           .WithPadding(30)
           .WithBackground("#ffffff");
    
    builder.AddHeading("Welcome to UI Builder!", 1);
    builder.AddParagraph("Build UIs with a fluent, easy-to-use API.");
    
    builder.AddDivider();
    
    builder.AddHeading("Login Form", 2);
    
    builder.BeginColumn();
    builder.AddInput("Username", "username");
    builder.AddInput("Password", "password");
    builder.AddButton("Login", "loginBtn");
    builder.EndColumn();
    
    builder.AddSpace(30);
    
    builder.AddHeading("Features", 2);
    
    builder.BeginRow();
    
    builder.BeginContainer("feature1")
           .WithPadding(20)
           .WithBackground("#e3f2fd");
    builder.AddHeading("Easy", 3);
    builder.AddParagraph("Simple and intuitive API");
    builder.EndContainer();
    
    builder.BeginContainer("feature2")
           .WithPadding(20)
           .WithBackground("#f3e5f5");
    builder.AddHeading("Fast", 3);
    builder.AddParagraph("Native C++ performance");
    builder.EndContainer();
    
    builder.BeginContainer("feature3")
           .WithPadding(20)
           .WithBackground("#e8f5e9");
    builder.AddHeading("Powerful", 3);
    builder.AddParagraph("Full HTML/CSS support");
    builder.EndContainer();
    
    builder.EndRow();
    
    builder.EndContainer();
    
    // Aplicar tema
    auto theme = ThemeBuilder::GitHubTheme();
    std::string themeCSS = ThemeBuilder::GenerateCSS(theme);
    
    // Obtener HTML y CSS
    std::string html = builder.GetHTML();
    std::string css = builder.GetCSS() + themeCSS;
    
    // Añadir estilos personalizados usando CSSHelper
    css += R"(
        h1 { color: #0d1117; }
        h2 { color: #161b22; margin-top: 30px; }
        h3 { color: #333333; margin: 0 0 10px 0; }
    )";
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "UI Builder demo running..." << std::endl;
    app.Run();
    
    return 0;
}
