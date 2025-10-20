#include "../include/Application.h"
#include <iostream>
#include <sstream>

using namespace DesktopFramework;

int main(int argc, char* argv[]) {
    std::cout << "=== Desktop Framework - Full Example ===" << std::endl;
    std::cout << "This example demonstrates advanced features" << std::endl;
    
    Application app("Full Featured App");
    
    if (!app.Initialize(1280, 800)) {
        std::cerr << "Failed to initialize application!" << std::endl;
        return 1;
    }
    
    // Aplicación completa con múltiples secciones
    std::string html = R"(
        <html>
            <body>
                <div id="sidebar">
                    <h2>Menu</h2>
                    <div class="menu-item">Dashboard</div>
                    <div class="menu-item">Projects</div>
                    <div class="menu-item">Settings</div>
                    <div class="menu-item">About</div>
                </div>
                
                <div id="main">
                    <div id="toolbar">
                        <h1>My Application</h1>
                    </div>
                    
                    <div id="content">
                        <div class="card">
                            <h3>Welcome!</h3>
                            <p>This is a full-featured desktop application built with the Desktop Framework.</p>
                        </div>
                        
                        <div class="card">
                            <h3>Statistics</h3>
                            <div class="stat-box">
                                <div class="stat-label">Projects</div>
                                <div class="stat-value">24</div>
                            </div>
                            <div class="stat-box">
                                <div class="stat-label">Tasks</div>
                                <div class="stat-value">156</div>
                            </div>
                            <div class="stat-box">
                                <div class="stat-label">Completed</div>
                                <div class="stat-value">89</div>
                            </div>
                        </div>
                        
                        <div class="card">
                            <h3>Recent Activity</h3>
                            <div class="activity-item">Updated project configuration</div>
                            <div class="activity-item">Added new feature</div>
                            <div class="activity-item">Fixed bug in renderer</div>
                        </div>
                    </div>
                    
                    <div id="statusbar">
                        <p>Ready | Version 1.0.0</p>
                    </div>
                </div>
            </body>
        </html>
    )";
    
    // CSS profesional
    std::string css = R"(
        body {
            background-color: #0d1117;
            margin: 0;
            padding: 0;
        }
        
        #sidebar {
            background-color: #161b22;
            width: 200px;
            height: 800px;
            padding: 20px;
            border-width: 0 1px 0 0;
            border-color: #30363d;
        }
        
        #sidebar h2 {
            color: #c9d1d9;
            font-size: 18px;
            margin: 0 0 20px 0;
        }
        
        .menu-item {
            background-color: #0d1117;
            color: #8b949e;
            padding: 12px 16px;
            margin: 5px 0;
            font-size: 14px;
            border-width: 1px;
            border-color: #21262d;
        }
        
        #main {
            background-color: #0d1117;
            margin-left: 240px;
            padding: 0;
        }
        
        #toolbar {
            background-color: #161b22;
            padding: 20px 30px;
            border-width: 0 0 1px 0;
            border-color: #30363d;
        }
        
        #toolbar h1 {
            color: #f0f6fc;
            font-size: 28px;
            margin: 0;
        }
        
        #content {
            padding: 30px;
        }
        
        .card {
            background-color: #161b22;
            padding: 25px;
            margin: 0 0 20px 0;
            border-width: 1px;
            border-color: #30363d;
        }
        
        .card h3 {
            color: #58a6ff;
            font-size: 20px;
            margin: 0 0 15px 0;
        }
        
        .card p {
            color: #c9d1d9;
            font-size: 14px;
            margin: 0;
        }
        
        .stat-box {
            background-color: #0d1117;
            padding: 15px;
            margin: 10px 10px 10px 0;
            border-width: 1px;
            border-color: #21262d;
            display: inline;
        }
        
        .stat-label {
            color: #8b949e;
            font-size: 12px;
            margin: 0 0 5px 0;
        }
        
        .stat-value {
            color: #58a6ff;
            font-size: 24px;
            margin: 0;
        }
        
        .activity-item {
            background-color: #0d1117;
            color: #c9d1d9;
            padding: 12px 16px;
            margin: 8px 0;
            font-size: 13px;
            border-width: 1px 1px 1px 3px;
            border-color: #21262d #21262d #21262d #58a6ff;
        }
        
        #statusbar {
            background-color: #161b22;
            padding: 8px 30px;
            border-width: 1px 0 0 0;
            border-color: #30363d;
        }
        
        #statusbar p {
            color: #8b949e;
            font-size: 12px;
            margin: 0;
        }
    )";
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "\n=== Framework Features ===" << std::endl;
    std::cout << "✓ Native C++ rendering" << std::endl;
    std::cout << "✓ HTML parser" << std::endl;
    std::cout << "✓ CSS parser with cascade" << std::endl;
    std::cout << "✓ Box model layout" << std::endl;
    std::cout << "✓ Cross-platform window management" << std::endl;
    std::cout << "\nApplication is running. Close the window to exit.\n" << std::endl;
    
    app.Run();
    
    return 0;
}
