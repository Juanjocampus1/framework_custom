# 🚀 START HERE - Desktop Framework v1.0.0

## Welcome! 👋

This is **Desktop Framework** - Build desktop apps with HTML/CSS + native C++ performance!

---

## ⚡ Quick Setup (5 Minutes)

### Step 1: Install Requirements

#### Windows:
1. **CMake** - [Download Installer](https://cmake.org/download/) or see [INSTALL_CMAKE.md](docs/INSTALL_CMAKE.md)
2. **Visual Studio 2019+** with "Desktop development with C++" workload

#### Linux:
```bash
sudo apt-get update
sudo apt-get install cmake g++ libx11-dev
```

### Step 2: Build

Open PowerShell (Windows) or Terminal (Linux) in this folder:

#### Windows (PowerShell):
```powershell
# Create build directory
mkdir build
cd build

# Configure
cmake .. -DBUILD_EXAMPLES=ON

# Build
cmake --build . --config Release

# Run examples
.\examples\Release\example_components.exe
.\examples\Release\example_builder.exe
.\examples\Release\example_dfx.exe
```

#### Linux:
```bash
# Create build directory
mkdir build && cd build

# Configure
cmake .. -DBUILD_EXAMPLES=ON

# Build
make -j4

# Run examples
./examples/example_components
./examples/example_builder
./examples/example_dfx
```

### Step 3: Explore

🎉 **It works!** Now explore:

1. **See the examples running** - Try all 6 examples
2. **Read the docs** - Start with [QUICKSTART.md](docs/QUICKSTART.md)
3. **Check components** - See [COMPONENTS.md](docs/COMPONENTS.md)
4. **Try UI Builder** - Read [UIBUILDER.md](docs/UIBUILDER.md)
5. **Learn DFX format** - Check [DFX_FORMAT.md](docs/DFX_FORMAT.md)

---

## 📖 What Can You Build?

### Using Components:
```cpp
#include "Application.h"
#include "Components.h"

using namespace DesktopFramework;
using namespace DesktopFramework::Components;

int main() {
    Application app("My App");
    app.Initialize(800, 600);
    
    // Create UI components
    Button btn("Click Me!", Button::Style::Primary);
    Input input("Enter text", Input::Type::Text);
    
    std::string html = "<html><body>" + 
                       input.Render() + 
                       btn.Render() + 
                       "</body></html>";
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(input.GetStyles() + btn.GetStyles());
    app.Run();
    
    return 0;
}
```

### Using UI Builder:
```cpp
#include "Application.h"
#include "UIBuilder.h"

using namespace DesktopFramework;

int main() {
    Application app("Builder Demo");
    app.Initialize(1000, 700);
    
    UIBuilder builder;
    
    // Fluent API
    builder.BeginContainer("main").WithPadding(30);
    builder.AddHeading("Welcome!", 1);
    builder.AddParagraph("Easy UI development");
    builder.BeginColumn();
    builder.AddInput("Email", "email");
    builder.AddButton("Submit", "btn");
    builder.EndColumn();
    builder.EndContainer();
    
    // Apply theme
    auto theme = ThemeBuilder::GitHubTheme();
    
    app.LoadHTMLString(builder.GetHTML());
    app.GetRenderer()->LoadCSS(builder.GetCSS() + ThemeBuilder::GenerateCSS(theme));
    app.Run();
    
    return 0;
}
```

### Using DFX Files:
Create **app.dfx**:
```xml
<dfx version="1.0">
  <template>
    <html>
      <body>
        <h1>My App</h1>
        <button>Click Me</button>
      </body>
    </html>
  </template>
  
  <style>
    body { padding: 20px; background: #f5f5f5; }
    h1 { color: #333; font-size: 32px; }
    button { padding: 12px 24px; background: #007bff; color: white; }
  </style>
</dfx>
```

Load it:
```cpp
#include "Application.h"
#include "UIBuilder.h"

int main() {
    Application app("DFX App");
    app.Initialize(800, 600);
    
    DFXParser parser;
    parser.LoadFromFile("app.dfx");
    
    app.LoadHTMLString(parser.GetHTML());
    app.GetRenderer()->LoadCSS(parser.GetCSS());
    app.Run();
    
    return 0;
}
```

---

## 📚 Documentation

### Getting Started:
- 📖 [Quick Start (5 min)](docs/QUICKSTART.md)
- 📘 [Getting Started Guide](docs/GETTING_STARTED.md)
- 📗 [API Reference](docs/API.md)

### New Features:
- 🧩 [Component System](docs/COMPONENTS.md) - 7 pre-built components
- 🏗️ [UI Builder](docs/UIBUILDER.md) - Fluent API
- 📄 [DFX Format](docs/DFX_FORMAT.md) - Unified files

### More:
- 🗺️ [All Documentation](docs/INDEX.md)
- 📋 [Project Summary](PROJECT_COMPLETE.md)
- ✅ [Feature Checklist](CHECKLIST.md)
- 🚧 [What's New in v1.0](ENHANCEMENTS.md)

---

## 🎯 What's Included?

### ✨ Core Features:
- ⚡ **Native Performance** - C++ rendering engine
- 🎨 **HTML/CSS** - Familiar web technologies
- 🖼️ **Cross-Platform** - Windows, Linux (macOS planned)
- 📦 **Zero Dependencies** - Pure C++17

### 🆕 New in v1.0:
- 🧩 **7 Components** - Button, Input, Card, Container, Navbar, Modal, Alert, Form
- 🏗️ **UI Builder** - Fluent API for rapid development
- 📄 **DFX Format** - HTML+CSS+JS in one file
- 🎨 **5 Themes** - Dark, Light, VS Code, GitHub, Material
- 🔧 **CSS Helpers** - Utilities for common patterns

---

## 💡 Examples Included

Run these to see the framework in action:

1. **example_basic** - Simple window demo
2. **example_html** - Advanced HTML/CSS
3. **example_full** - Complete application
4. **example_components** - Component showcase 🆕
5. **example_builder** - UI Builder demo 🆕
6. **example_dfx** - DFX file loading 🆕

---

## 🐛 Troubleshooting

### CMake not found?
- Windows: Install from [cmake.org](https://cmake.org/download/) and add to PATH
- See detailed guide: [INSTALL_CMAKE.md](docs/INSTALL_CMAKE.md)

### Build fails?
- Windows: Install Visual Studio with C++ workload
- Linux: Install `g++` and `libx11-dev`
- Check [BUILD.md](docs/BUILD.md) for detailed instructions

### Examples don't run?
- Make sure build succeeded
- Check `build/examples/` folder
- Try Debug build: `cmake --build . --config Debug`

---

## 🎓 Learning Path

1. **Day 1:** Build and run examples
2. **Day 2:** Read [QUICKSTART.md](docs/QUICKSTART.md) and [API.md](docs/API.md)
3. **Day 3:** Try [Component System](docs/COMPONENTS.md)
4. **Day 4:** Explore [UI Builder](docs/UIBUILDER.md)
5. **Day 5:** Build your first app!

---

## 🚀 Your First App

### Create CMakeLists.txt:
```cmake
cmake_minimum_required(VERSION 3.15)
project(MyApp)

set(CMAKE_CXX_STANDARD 17)

# Add Desktop Framework
add_subdirectory(path/to/framework-custom)

# Your app
add_executable(myapp main.cpp)
target_link_libraries(myapp PRIVATE DesktopFramework)
```

### Create main.cpp:
```cpp
#include <Application.h>
#include <Components.h>

using namespace DesktopFramework;
using namespace DesktopFramework::Components;

int main() {
    Application app("My First App");
    app.Initialize(800, 600);
    
    Button btn("Hello World!", Button::Style::Primary);
    
    std::string html = "<html><body style=\"padding:30px;\">";
    html += "<h1>My First Desktop App!</h1>";
    html += btn.Render();
    html += "</body></html>";
    
    std::string css = "h1 { color: #333; } " + btn.GetStyles();
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    app.Run();
    
    return 0;
}
```

### Build and run:
```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
./myapp  # or myapp.exe on Windows
```

---

## 🤝 Get Help

- 📖 Read the [docs](docs/INDEX.md)
- 💡 Check [examples](examples/)
- 🐛 Found a bug? Report on GitHub
- 💬 Questions? Check [CONTRIBUTING.md](docs/CONTRIBUTING.md)

---

## 🎉 You're Ready!

Desktop Framework v1.0.0 is complete and ready to use.

**Next Step:** Build the project and run the examples! 🚀

```bash
mkdir build && cd build
cmake .. -DBUILD_EXAMPLES=ON
cmake --build . --config Release
```

---

**Made with ❤️ and C++** | [Full Documentation](docs/INDEX.md) | [GitHub](#)
