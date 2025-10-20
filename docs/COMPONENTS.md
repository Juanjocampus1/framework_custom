# Component System

Desktop Framework includes a complete component library for building UIs quickly and easily.

## Available Components

### Button
Styled buttons with multiple variants:
- Primary
- Secondary  
- Success
- Danger
- Warning

```cpp
#include <Components.h>

using namespace DesktopFramework::Components;

// Create buttons
Button primaryBtn("Click Me", Button::Style::Primary);
primaryBtn.SetId("btn1")
          .SetSize("large");

Button dangerBtn("Delete", Button::Style::Danger);
dangerBtn.SetDisabled(true);

// Render to HTML
std::string html = primaryBtn.Render();
std::string css = primaryBtn.GetStyles();
```

### Input
Form inputs with type validation:
- Text
- Password
- Email
- Number

```cpp
Input emailInput("Enter email", Input::Type::Email);
emailInput.SetId("email")
          .SetRequired(true)
          .SetValue("user@example.com");

Input passwordInput("Password", Input::Type::Password);
passwordInput.SetId("password");
```

### Card
Content cards with optional header and footer:

```cpp
Card card("Card Title", "Card content goes here");
card.SetFooter("Footer text")
    .SetId("myCard");
```

### Container
Layout containers with Flex or Grid:

```cpp
Container main(Container::Layout::Flex);
main.SetDirection(Container::Direction::Column)
    .SetPadding(20)
    .SetGap(15);
```

### Navbar
Navigation bars with items:

```cpp
Navbar navbar("My App");
navbar.AddItem("Home", "#", true)  // active
      .AddItem("About", "#")
      .AddItem("Contact", "#")
      .SetTheme("dark");
```

### Alert
Notification alerts:
- Info
- Success
- Warning
- Error

```cpp
Alert successAlert("Success!", Alert::Type::Success);
successAlert.SetDismissible(true);
```

### Modal
Dialog windows:

```cpp
Modal modal("Confirm Action", "Are you sure?");
modal.SetFooter("Cancel | OK")
     .SetVisible(true);
```

### Form
Complete forms with validation:

```cpp
Form form("/submit");
form.AddField("username", "Username", true)
    .AddField("email", "Email", true)
    .SetMethod("POST");
```

## Using Components

### 1. Include the Header
```cpp
#include <Components.h>
using namespace DesktopFramework::Components;
```

### 2. Create Components
```cpp
Button btn("Submit", Button::Style::Primary);
btn.SetId("submitBtn").SetSize("large");

Input input("Name", Input::Type::Text);
input.SetRequired(true);
```

### 3. Generate HTML/CSS
```cpp
std::string html = "<div>";
html += input.Render();
html += btn.Render();
html += "</div>";

std::string css = input.GetStyles() + btn.GetStyles();
```

### 4. Load into Application
```cpp
app.LoadHTMLString(html);
app.GetRenderer()->LoadCSS(css);
```

## Complete Example

```cpp
#include <Application.h>
#include <Components.h>

using namespace DesktopFramework;
using namespace DesktopFramework::Components;

int main() {
    Application app("Components Demo");
    app.Initialize(800, 600);
    
    // Create navbar
    Navbar navbar("My App");
    navbar.AddItem("Home", "#", true)
          .AddItem("About", "#");
    
    // Create alert
    Alert alert("Welcome!", Alert::Type::Info);
    
    // Create form
    Input email("Email", Input::Type::Email);
    email.SetId("email").SetRequired(true);
    
    Button submit("Submit", Button::Style::Primary);
    
    // Build HTML
    std::string html = "<html><body>";
    html += navbar.Render();
    html += "<div style=\"padding:30px;\">";
    html += alert.Render();
    html += email.Render();
    html += submit.Render();
    html += "</div></body></html>";
    
    // Get styles
    std::string css = navbar.GetStyles();
    css += alert.GetStyles();
    css += email.GetStyles();
    css += submit.GetStyles();
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    app.Run();
    
    return 0;
}
```

## Component Methods

All components support:

### Common Methods
- `SetId(string)` - Set element ID
- `SetClass(string)` - Add CSS class
- `Render()` - Generate HTML string
- `GetStyles()` - Get component CSS

### Styling
Components come with built-in professional styles. You can override them using custom CSS.

### Future Features
- Event handlers
- Two-way data binding
- Custom validators
- Animation support
