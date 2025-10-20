#include "../include/Application.h"
#include "../include/Components.h"
#include <iostream>

using namespace DesktopFramework;
using namespace DesktopFramework::Components;

int main() {
    std::cout << "=== Desktop Framework - Components Example ===" << std::endl;
    
    Application app("Components Demo");
    
    if (!app.Initialize(1200, 800)) {
        std::cerr << "Failed to initialize!" << std::endl;
        return 1;
    }
    
    // Crear componentes
    Navbar navbar("My App");
    navbar.AddItem("Home", "#", true)
          .AddItem("About", "#")
          .AddItem("Contact", "#")
          .SetTheme("dark");
    
    Button primaryBtn("Click Me", Button::Style::Primary);
    primaryBtn.SetId("btn1").SetSize("large");
    
    Button successBtn("Success", Button::Style::Success);
    successBtn.SetId("btn2");
    
    Button dangerBtn("Delete", Button::Style::Danger);
    dangerBtn.SetId("btn3");
    
    Card card1("Welcome", "This is a card component with title and content");
    card1.SetFooter("Card footer text").SetId("card1");
    
    Card card2("Features", "Components make UI development super easy!");
    card2.SetId("card2");
    
    Alert infoAlert("This is an info alert!", Alert::Type::Info);
    infoAlert.SetDismissible(true);
    
    Alert successAlert("Operation completed successfully!", Alert::Type::Success);
    
    Input emailInput("Enter your email", Input::Type::Email);
    emailInput.SetId("email").SetRequired(true);
    
    Input passwordInput("Enter password", Input::Type::Password);
    passwordInput.SetId("password");
    
    Container mainContainer(Container::Layout::Flex);
    mainContainer.SetDirection(Container::Direction::Column)
                 .SetPadding(20)
                 .SetGap(20);
    
    // Construir HTML
    std::string html = R"(
        <html>
            <body>
    )";
    
    html += navbar.Render();
    
    html += "<div style=\"padding:30px;\">";
    
    html += "<h1>Component System Demo</h1>";
    html += "<p>Desktop Framework now includes a complete component library!</p>";
    
    html += "<h2>Alerts</h2>";
    html += infoAlert.Render();
    html += successAlert.Render();
    
    html += "<h2>Buttons</h2>";
    html += "<div>";
    html += primaryBtn.Render();
    html += successBtn.Render();
    html += dangerBtn.Render();
    html += "</div>";
    
    html += "<h2>Forms</h2>";
    html += "<div>";
    html += emailInput.Render();
    html += passwordInput.Render();
    html += Button("Submit", Button::Style::Primary).Render();
    html += "</div>";
    
    html += "<h2>Cards</h2>";
    html += "<div style=\"display:flex; gap:20px;\">";
    html += card1.Render();
    html += card2.Render();
    html += "</div>";
    
    html += "</div>"; // padding div
    
    html += R"(
            </body>
        </html>
    )";
    
    // Recopilar todos los estilos
    std::string css = navbar.GetStyles();
    css += primaryBtn.GetStyles();
    css += card1.GetStyles();
    css += infoAlert.GetStyles();
    css += emailInput.GetStyles();
    
    css += R"(
        body {
            margin: 0;
            padding: 0;
            background-color: #f5f5f5;
        }
        h1 {
            color: #333333;
            font-size: 32px;
            margin: 0 0 10px 0;
        }
        h2 {
            color: #666666;
            font-size: 24px;
            margin: 30px 0 15px 0;
        }
        p {
            color: #666666;
            font-size: 16px;
        }
    )";
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "Components demo running..." << std::endl;
    app.Run();
    
    return 0;
}
