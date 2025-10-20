# UI Builder

The UI Builder provides a fluent, declarative API for building user interfaces quickly and easily.

## Features

- **Fluent API**: Chain method calls for clean, readable code
- **Type-safe**: C++ compile-time checking
- **Automatic Layout**: Smart container management
- **Theme Support**: Pre-built themes included

## UIBuilder Class

### Basic Usage

```cpp
#include <UIBuilder.h>

using namespace DesktopFramework;

UIBuilder builder;

// Build interface
builder.BeginContainer("main")
       .WithPadding(30)
       .WithBackground("#ffffff");

builder.AddHeading("Welcome", 1);
builder.AddParagraph("This is easy!");

builder.EndContainer();

// Get HTML and CSS
std::string html = builder.GetHTML();
std::string css = builder.GetCSS();
```

### Available Methods

#### Structure
- `BeginContainer(id)` - Start a container
- `EndContainer()` - End current container
- `BeginRow()` - Start flex row
- `BeginColumn()` - Start flex column
- `EndRow()` / `EndColumn()` - End layout

#### Content
- `AddHeading(text, level)` - Add h1-h6
- `AddParagraph(text)` - Add paragraph
- `AddButton(text, id)` - Add button
- `AddInput(placeholder, id)` - Add input
- `AddImage(src, alt)` - Add image
- `AddLink(text, href)` - Add link
- `AddDivider()` - Add horizontal rule
- `AddSpace(pixels)` - Add vertical space

#### Container Styling
- `WithPadding(pixels)` - Set padding
- `WithBackground(color)` - Set background
- `WithBorder(color)` - Set border

## Complete Example

```cpp
#include <Application.h>
#include <UIBuilder.h>

int main() {
    Application app("UI Builder Demo");
    app.Initialize(1000, 700);
    
    UIBuilder builder;
    
    // Header
    builder.BeginContainer("header")
           .WithPadding(20)
           .WithBackground("#282c34");
    
    builder.AddHeading("My Application", 1);
    
    builder.EndContainer();
    
    // Main content
    builder.BeginContainer("main")
           .WithPadding(30);
    
    builder.AddHeading("Login", 2);
    
    builder.BeginColumn();
    builder.AddInput("Username", "username");
    builder.AddInput("Password", "password");
    builder.AddButton("Login", "loginBtn");
    builder.EndColumn();
    
    builder.EndContainer();
    
    // Get HTML/CSS
    std::string html = builder.GetHTML();
    std::string css = builder.GetCSS();
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    app.Run();
    
    return 0;
}
```

## ThemeBuilder

Pre-built professional themes:

### Available Themes

```cpp
// Dark theme
auto dark = ThemeBuilder::DarkTheme();

// Light theme
auto light = ThemeBuilder::LightTheme();

// VS Code theme
auto vscode = ThemeBuilder::VSCodeTheme();

// GitHub theme
auto github = ThemeBuilder::GitHubTheme();

// Material theme
auto material = ThemeBuilder::MaterialTheme();

// Generate CSS
std::string css = ThemeBuilder::GenerateCSS(theme);
```

### Theme Structure

```cpp
struct Theme {
    std::string name;
    std::string background;
    std::string foreground;
    std::string primary;
    std::string secondary;
    std::string accent;
    std::string border;
    std::string hover;
};
```

### Using Themes

```cpp
UIBuilder builder;

// Build your UI
builder.BeginContainer("app").WithPadding(20);
builder.AddHeading("Hello", 1);
builder.EndContainer();

// Apply theme
auto theme = ThemeBuilder::GitHubTheme();
std::string themeCSS = ThemeBuilder::GenerateCSS(theme);

// Combine
std::string html = builder.GetHTML();
std::string css = builder.GetCSS() + themeCSS;

app.LoadHTMLString(html);
app.GetRenderer()->LoadCSS(css);
```

## CSSHelper

Utility functions for common CSS patterns:

### Layout Utilities

```cpp
// Flex layouts
std::string css = CSSHelper::FlexRow();  // display:flex; flex-direction:row;
css += CSSHelper::FlexColumn();          // display:flex; flex-direction:column;

// Spacing
css += CSSHelper::Padding(20);           // padding:20px;
css += CSSHelper::Margin(10, 20);        // margin:10px 20px;

// Sizing
css += CSSHelper::FullWidth();           // width:100%;
css += CSSHelper::FullHeight();          // height:100%;
css += CSSHelper::Size(300, 200);        // width:300px; height:200px;
```

### Color Utilities

```cpp
// Background
css += CSSHelper::Background("#282c34");

// Text
css += CSSHelper::TextColor("#ffffff");

// Border
css += CSSHelper::Border(1, "#cccccc");
css += CSSHelper::BorderRadius(8);
```

### Typography

```cpp
// Font
css += CSSHelper::FontFamily("Arial, sans-serif");
css += CSSHelper::FontSize(16);
css += CSSHelper::FontWeight(700);  // bold

// Text alignment
css += CSSHelper::TextAlign("center");
```

### Effects

```cpp
// Shadow
css += CSSHelper::BoxShadow(0, 2, 10, "rgba(0,0,0,0.1)");

// Transition
css += CSSHelper::Transition("all", 0.3);
```

### Using CSSHelper

```cpp
std::string css = ".myClass {";
css += CSSHelper::FlexRow();
css += CSSHelper::Padding(20);
css += CSSHelper::Background("#ffffff");
css += CSSHelper::Border(1, "#e1e4e8");
css += CSSHelper::BorderRadius(6);
css += CSSHelper::BoxShadow(0, 1, 3, "rgba(0,0,0,0.1)");
css += "}";
```

## Best Practices

### 1. Use Containers for Layout
```cpp
builder.BeginContainer("layout")
       .WithPadding(20);
// Add content
builder.EndContainer();
```

### 2. Combine with Themes
```cpp
auto theme = ThemeBuilder::VSCodeTheme();
std::string css = builder.GetCSS() + ThemeBuilder::GenerateCSS(theme);
```

### 3. Keep It Simple
```cpp
// Good - clear structure
builder.BeginColumn();
builder.AddHeading("Title", 2);
builder.AddParagraph("Content");
builder.EndColumn();

// Avoid deeply nested structures
```

### 4. Use Components for Complex UI
For more complex elements, use the Component system instead.

## Advantages

- **Fast Development**: Build UIs in minutes
- **Consistent Styling**: Themes ensure professional look
- **Type Safety**: Compiler catches errors
- **Readable Code**: Fluent API is self-documenting
- **Maintainable**: Easy to modify and extend

## Future Enhancements

- Grid layout support
- Animation helpers
- Responsive utilities
- Custom theme creation
- Component integration
