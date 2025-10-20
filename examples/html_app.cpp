#include "../include/Application.h"
#include <iostream>

using namespace DesktopFramework;

int main(int argc, char* argv[]) {
    std::cout << "=== Desktop Framework - HTML Example ===" << std::endl;
    
    Application app("HTML & CSS Demo");
    
    if (!app.Initialize(1024, 768)) {
        std::cerr << "Failed to initialize application!" << std::endl;
        return 1;
    }
    
    // HTML más complejo
    std::string html = R"(
        <html>
            <body>
                <div id="header">
                    <h1>Desktop Framework</h1>
                    <p>Build desktop apps with HTML & CSS</p>
                </div>
                
                <div class="content">
                    <h2>Features</h2>
                    <div class="feature-box">
                        <h3>Fast Rendering</h3>
                        <p>Native C++ rendering engine</p>
                    </div>
                    
                    <div class="feature-box">
                        <h3>HTML & CSS</h3>
                        <p>Use familiar web technologies</p>
                    </div>
                    
                    <div class="feature-box">
                        <h3>Cross Platform</h3>
                        <p>Windows, Linux, and macOS</p>
                    </div>
                </div>
                
                <div id="footer">
                    <p>Made with Desktop Framework</p>
                </div>
            </body>
        </html>
    )";
    
    // CSS con más estilos
    std::string css = R"(
        body {
            background-color: #1e1e1e;
            margin: 0;
            padding: 0;
        }
        
        #header {
            background-color: #2d2d2d;
            padding: 30px;
            border-width: 0 0 3px 0;
            border-color: #007acc;
        }
        
        #header h1 {
            color: #ffffff;
            font-size: 48px;
            margin: 0 0 10px 0;
        }
        
        #header p {
            color: #cccccc;
            font-size: 20px;
            margin: 0;
        }
        
        .content {
            padding: 30px;
        }
        
        .content h2 {
            color: #ffffff;
            font-size: 32px;
            margin: 0 0 20px 0;
        }
        
        .feature-box {
            background-color: #2d2d2d;
            padding: 20px;
            margin: 15px 0;
            border-width: 1px;
            border-color: #3e3e3e;
        }
        
        .feature-box h3 {
            color: #007acc;
            font-size: 24px;
            margin: 0 0 10px 0;
        }
        
        .feature-box p {
            color: #cccccc;
            font-size: 16px;
            margin: 0;
        }
        
        #footer {
            background-color: #2d2d2d;
            padding: 20px;
            margin-top: 30px;
        }
        
        #footer p {
            color: #888888;
            font-size: 14px;
            margin: 0;
        }
    )";
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "Application running..." << std::endl;
    app.Run();
    
    return 0;
}
