#include "../include/Application.h"
#include <iostream>

using namespace DesktopFramework;

int main() {
    std::cout << "=== Desktop Framework - Simple Test ===" << std::endl;
    
    Application app("Simple Test");
    
    if (!app.Initialize(800, 600)) {
        std::cerr << "Failed to initialize!" << std::endl;
        return 1;
    }
    
    // HTML super simple para testear
    std::string html = R"(
        <html>
            <body>
                <h1>Hello World!</h1>
                <p>This is a test paragraph.</p>
                <div>A simple div element</div>
            </body>
        </html>
    )";
    
    // CSS simple
    std::string css = R"(
        body {
            background-color: #FFFFFF;
            padding: 20px;
        }
        
        h1 {
            color: #FF0000;
            font-size: 32px;
            margin-bottom: 10px;
        }
        
        p {
            color: #0000FF;
            font-size: 18px;
            margin-bottom: 10px;
        }
        
        div {
            color: #00FF00;
            font-size: 16px;
        }
    )";
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "Simple test running..." << std::endl;
    app.Run();
    
    return 0;
}
