# Desktop Framework

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![License](https://img.shields.io/badge/license-MIT-green)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

Un framework revolucionario para crear aplicaciones de escritorio usando **HTML/CSS** para el frontend y **C++** para el backend, compilando todo a código nativo para máxima eficiencia.

## 🚀 Características

### Core Engine
- **⚡ Alto Rendimiento**: Motor de renderizado en C++ nativo
- **🎨 HTML & CSS**: Usa tecnologías web familiares para diseñar UIs
- **🔧 Box Model**: Implementación completa del modelo de cajas CSS
- **📦 Parser HTML/CSS**: Parsers completos desde cero
- **🖼️ Sistema de Ventanas**: Soporte multiplataforma (Win32, X11)
- **🎯 Render Tree**: Árbol de renderizado optimizado
- **🌈 Estilos en Cascada**: Sistema de especificidad CSS
- **📐 Layout Engine**: Cálculo automático de layouts

### 🆕 New Features
- **🧩 Component System**: 7+ pre-built UI components (Button, Input, Card, Navbar, etc.)
- **🏗️ UI Builder**: Fluent API for rapid UI development
- **📄 DFX Format**: Unified file format (HTML + CSS + JS in one file)
- **🎨 Theme Builder**: 5 professional themes (Dark, Light, VS Code, GitHub, Material)
- **🔧 CSS Helper**: Utility functions for common CSS patterns

## 🏗️ Arquitectura

```
┌─────────────────────────────────────┐
│        Application Layer            │
│  (Tu código de aplicación)          │
└───────────────┬─────────────────────┘
                │
┌───────────────▼─────────────────────┐
│      Desktop Framework API          │
│  - Application                      │
│  - Window Management                │
│  - Event System                     │
└───────────────┬─────────────────────┘
                │
┌───────────────▼─────────────────────┐
│       Rendering Engine              │
│  - HTML Parser                      │
│  - CSS Parser                       │
│  - Render Tree                      │
│  - Layout Calculator                │
└───────────────┬─────────────────────┘
                │
┌───────────────▼─────────────────────┐
│      Native Platform Layer          │
│  - Win32 (Windows)                  │
│  - X11 (Linux)                      │
│  - Cocoa (macOS)                    │
└─────────────────────────────────────┘
```

## 📋 Requisitos

### Windows
- Visual Studio 2019 o superior (con C++17)
- CMake 3.15+
- Windows SDK

### Linux
- GCC 7+ o Clang 5+
- CMake 3.15+
- X11 development libraries
  ```bash
  sudo apt-get install libx11-dev
  ```

### macOS
- Xcode 10+
- CMake 3.15+

## 🔨 Compilación

### 1. Clonar el repositorio
```bash
git clone https://github.com/tuusuario/desktop-framework.git
cd desktop-framework
```

### 2. Crear directorio de build
```bash
mkdir build
cd build
```

### 3. Configurar con CMake

**Windows (Visual Studio):**
```bash
cmake .. -G "Visual Studio 16 2019"
```

**Linux/macOS:**
```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
```

### 4. Compilar

**Windows:**
```bash
cmake --build . --config Release
```

**Linux/macOS:**
```bash
make -j4
```

### 5. Ejecutar ejemplos
```bash
# Windows
.\examples\Release\example_basic.exe
.\examples\Release\example_html.exe
.\examples\Release\example_full.exe

# Linux/macOS
./examples/example_basic
./examples/example_html
./examples/example_full
```

## 📚 Uso Básico

### Ejemplo Simple

```cpp
#include "Application.h"

using namespace DesktopFramework;

int main() {
    // Crear aplicación
    Application app("Mi App");
    
    // Inicializar ventana
    app.Initialize(800, 600);
    
    // Definir HTML
    std::string html = R"(
        <html>
            <body>
                <h1>Hola Mundo!</h1>
                <p>Mi primera app con Desktop Framework</p>
            </body>
        </html>
    )";
    
    // Definir CSS
    std::string css = R"(
        body {
            background-color: #f0f0f0;
            padding: 20px;
        }
        
        h1 {
            color: #333;
            font-size: 32px;
        }
        
        p {
            color: #666;
            font-size: 16px;
        }
    )";
    
    // Cargar contenido
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    // Ejecutar
    app.Run();
    
    return 0;
}
```

### 🆕 Using Components

```cpp
#include "Application.h"
#include "Components.h"

using namespace DesktopFramework;
using namespace DesktopFramework::Components;

int main() {
    Application app("Component Demo");
    app.Initialize(800, 600);
    
    // Create components
    Button btn("Click Me", Button::Style::Primary);
    btn.SetId("myBtn").SetSize("large");
    
    Input input("Enter name", Input::Type::Text);
    input.SetRequired(true);
    
    // Build HTML
    std::string html = "<html><body>";
    html += "<div style=\"padding:30px;\">";
    html += input.Render();
    html += btn.Render();
    html += "</div></body></html>";
    
    // Get styles
    std::string css = input.GetStyles() + btn.GetStyles();
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    app.Run();
    
    return 0;
}
```

### 🆕 Using UI Builder

```cpp
#include "Application.h"
#include "UIBuilder.h"

using namespace DesktopFramework;

int main() {
    Application app("Builder Demo");
    app.Initialize(1000, 700);
    
    UIBuilder builder;
    
    // Build UI with fluent API
    builder.BeginContainer("main").WithPadding(30);
    builder.AddHeading("Welcome!", 1);
    builder.AddParagraph("Easy UI development");
    
    builder.BeginColumn();
    builder.AddInput("Email", "email");
    builder.AddButton("Submit", "submitBtn");
    builder.EndColumn();
    
    builder.EndContainer();
    
    // Apply theme
    auto theme = ThemeBuilder::GitHubTheme();
    std::string css = builder.GetCSS() + ThemeBuilder::GenerateCSS(theme);
    
    app.LoadHTMLString(builder.GetHTML());
    app.GetRenderer()->LoadCSS(css);
    app.Run();
    
    return 0;
}
```

### 🆕 Using DFX Files

**app.dfx:**
```xml
<dfx version="1.0">
  <template>
    <html>
      <body>
        <h1>My App</h1>
        <button id="btn">Click</button>
      </body>
    </html>
  </template>
  
  <style>
    body { padding: 20px; }
    h1 { color: #333; }
  </style>
  
  <script>
    // JavaScript code here
  </script>
</dfx>
```

**main.cpp:**
```cpp
#include "Application.h"
#include "UIBuilder.h"

using namespace DesktopFramework;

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

### Estructura de tu Proyecto

```
mi-proyecto/
├── CMakeLists.txt
├── src/
│   └── main.cpp
├── assets/
│   ├── index.html
│   └── style.css
└── app.dfx
```

## 🎨 HTML/CSS Soportados

### Elementos HTML
- `<html>`, `<body>`
- `<div>`, `<span>`
- `<h1>` - `<h6>`
- `<p>`
- `<img>` (próximamente)
- `<a>` (próximamente)

### Propiedades CSS

#### Layout
- `width`, `height`
- `margin`, `margin-top`, `margin-right`, `margin-bottom`, `margin-left`
- `padding`, `padding-top`, `padding-right`, `padding-bottom`, `padding-left`
- `display` (block, inline)

#### Visual
- `background-color`
- `color`
- `border-width`, `border-color`
- `font-size`

#### Selectores
- Tag selector: `div`, `p`, `h1`
- Class selector: `.mi-clase`
- ID selector: `#mi-id`
- Universal selector: `*`

## 📖 Ejemplos Incluidos

### 1. Basic App (`example_basic`)
Ventana simple con HTML y CSS básico.

### 2. HTML App (`example_html`)
Demostración de características HTML/CSS más avanzadas.

### 3. Full App (`example_full`)
Aplicación completa con sidebar, toolbar y múltiples componentes.

## 🔧 API Reference

### Application

```cpp
// Constructor
Application(const std::string& appName);

// Inicializar
bool Initialize(int width, int height);

// Loop principal
void Run();

// Cargar contenido
bool LoadHTMLString(const std::string& htmlContent);
bool LoadHTML(const std::string& htmlPath);
bool LoadCSS(const std::string& cssPath);

// Cerrar
void Quit();
```

### Window

```cpp
// Crear ventana
bool Create();

// Control
void Show();
void Hide();
void SetTitle(const std::string& title);

// Callbacks
void SetResizeCallback(ResizeCallback callback);
void SetCloseCallback(CloseCallback callback);
```

### Renderer

```cpp
// Inicializar
bool Initialize();

// Renderizar
void Render();
void Clear();
void Present();

// Contenido
bool LoadHTML(const std::string& htmlContent);
bool LoadCSS(const std::string& cssContent);
```

## 🗺️ Roadmap

### ✅ v1.0.0 (Completado)
- [x] Motor de renderizado HTML/CSS
- [x] Sistema de ventanas multiplataforma
- [x] Parser HTML completo
- [x] Parser CSS con especificidad
- [x] Render tree y layout engine
- [x] Component system
- [x] UI Builder API
- [x] DFX file format
- [x] Theme builder
- [x] CSS helpers

### v1.1.0 (En Desarrollo)
- [ ] Sistema de eventos (mouse, teclado)
- [ ] Soporte para imágenes
- [ ] Font rendering mejorado
- [ ] Más propiedades CSS
- [ ] Component animations
- [ ] Hot reload para DFX files

### v1.2.0
- [ ] JavaScript engine (V8/QuickJS)
- [ ] API de JavaScript
- [ ] DOM manipulation desde JS
- [ ] Event listeners
- [ ] DFX script execution
- [ ] Two-way data binding

### v2.0.0
- [ ] Flexbox layout completo
- [ ] Grid layout
- [ ] Animaciones CSS
- [ ] Transiciones
- [ ] WebGL/OpenGL rendering
- [ ] Plugin system

## 🤝 Contribuir

¡Las contribuciones son bienvenidas! Por favor:

1. Fork el proyecto
2. Crea una rama para tu feature (`git checkout -b feature/AmazingFeature`)
3. Commit tus cambios (`git commit -m 'Add some AmazingFeature'`)
4. Push a la rama (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

## 📝 Licencia

Este proyecto está bajo la licencia MIT. Ver el archivo `LICENSE` para más detalles.

## 🙏 Agradecimientos

- Inspirado por Electron, pero con la eficiencia de C++
- Diseñado para desarrolladores que quieren el poder de C++ con la simplicidad de HTML/CSS

## 📧 Contacto

Tu Nombre - [@tuhandle](https://twitter.com/tuhandle)

Project Link: [https://github.com/tuusuario/desktop-framework](https://github.com/tuusuario/desktop-framework)

---

**Hecho con ❤️ y C++**
