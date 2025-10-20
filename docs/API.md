# Desktop Framework - API Documentation

## Table of Contents

1. [Core Classes](#core-classes)
2. [Window Management](#window-management)
3. [Rendering](#rendering)
4. [HTML/CSS Parsing](#htmlcss-parsing)
5. [Layout System](#layout-system)

---

## Core Classes

### Application

La clase principal que controla el ciclo de vida de la aplicación.

#### Constructor

```cpp
Application(const std::string& appName)
```

**Parámetros:**
- `appName`: Nombre de la aplicación

**Ejemplo:**
```cpp
Application app("Mi Aplicación");
```

#### Methods

##### Initialize

```cpp
bool Initialize(int width, int height)
```

Inicializa la aplicación y crea la ventana principal.

**Parámetros:**
- `width`: Ancho de la ventana en píxeles
- `height`: Alto de la ventana en píxeles

**Retorna:** `true` si se inicializó correctamente, `false` en caso de error

##### Run

```cpp
void Run()
```

Inicia el loop principal de la aplicación. Este método bloquea hasta que la aplicación se cierre.

##### Quit

```cpp
void Quit()
```

Detiene el loop principal y cierra la aplicación.

##### LoadHTMLString

```cpp
bool LoadHTMLString(const std::string& htmlContent)
```

Carga HTML desde un string.

**Parámetros:**
- `htmlContent`: Contenido HTML como string

##### LoadHTML

```cpp
bool LoadHTML(const std::string& htmlPath)
```

Carga HTML desde un archivo (próximamente).

##### GetWindow

```cpp
Window* GetWindow() const
```

Obtiene un puntero a la ventana.

##### GetRenderer

```cpp
Renderer* GetRenderer() const
```

Obtiene un puntero al renderer.

---

## Window Management

### Window

Representa una ventana del sistema operativo.

#### WindowProperties

```cpp
struct WindowProperties {
    std::string title;
    int width;
    int height;
    bool resizable;
    bool fullscreen;
}
```

#### Constructor

```cpp
Window(const WindowProperties& props)
```

#### Methods

##### Create

```cpp
bool Create()
```

Crea la ventana nativa.

##### Show / Hide

```cpp
void Show()
void Hide()
```

Muestra u oculta la ventana.

##### SetTitle

```cpp
void SetTitle(const std::string& title)
```

Cambia el título de la ventana.

##### Callbacks

```cpp
using ResizeCallback = std::function<void(int width, int height)>;
using CloseCallback = std::function<void()>;

void SetResizeCallback(ResizeCallback callback);
void SetCloseCallback(CloseCallback callback);
```

**Ejemplo:**
```cpp
window->SetCloseCallback([]() {
    std::cout << "Window is closing!" << std::endl;
});

window->SetResizeCallback([](int w, int h) {
    std::cout << "Window resized to " << w << "x" << h << std::endl;
});
```

---

## Rendering

### Renderer

Motor de renderizado que procesa HTML/CSS y dibuja en la ventana.

#### Constructor

```cpp
Renderer(Window* window)
```

#### Methods

##### Initialize

```cpp
bool Initialize()
```

Inicializa el sistema de renderizado.

##### LoadHTML

```cpp
bool LoadHTML(const std::string& htmlContent)
```

Parsea y carga contenido HTML.

##### LoadCSS

```cpp
bool LoadCSS(const std::string& cssContent)
```

Parsea y carga estilos CSS.

##### Clear

```cpp
void Clear()
```

Limpia el buffer de renderizado.

##### Render

```cpp
void Render()
```

Renderiza el contenido actual.

##### Present

```cpp
void Present()
```

Presenta el frame buffer en la ventana.

##### Drawing Primitives

```cpp
void DrawRect(int x, int y, int width, int height, uint32_t color);
void DrawText(const std::string& text, int x, int y, uint32_t color, int fontSize);
void DrawImage(const std::string& path, int x, int y, int width, int height);
```

---

## HTML/CSS Parsing

### HTMLParser

Parser de HTML que construye un árbol DOM.

#### DOMNode

```cpp
struct DOMNode {
    NodeType type;                                    // Element, Text, Comment
    std::string tagName;                              // Nombre del tag
    std::string textContent;                          // Contenido de texto
    std::map<std::string, std::string> attributes;    // Atributos
    std::vector<std::shared_ptr<DOMNode>> children;   // Nodos hijos
    DOMNode* parent;                                  // Nodo padre
    
    std::string GetAttribute(const std::string& name) const;
    bool HasAttribute(const std::string& name) const;
}
```

#### Methods

##### Parse

```cpp
std::shared_ptr<DOMNode> Parse(const std::string& html)
```

Parsea HTML y retorna el árbol DOM.

##### Query Methods

```cpp
std::vector<DOMNode*> GetElementsByTagName(const std::string& tagName);
DOMNode* GetElementById(const std::string& id);
std::vector<DOMNode*> GetElementsByClassName(const std::string& className);
```

### CSSParser

Parser de CSS que extrae reglas de estilo.

#### CSSRule

```cpp
struct CSSRule {
    std::vector<CSSSelector> selectors;
    std::vector<CSSDeclaration> declarations;
    int specificity;
}
```

#### CSSSelector

```cpp
enum class SelectorType { Tag, Class, Id, Universal };

struct CSSSelector {
    SelectorType type;
    std::string value;
}
```

#### CSSDeclaration

```cpp
struct CSSDeclaration {
    std::string property;
    std::string value;
}
```

#### Methods

##### Parse

```cpp
void Parse(const std::string& css)
```

Parsea CSS y extrae reglas.

##### ComputeStyle

```cpp
std::map<std::string, std::string> ComputeStyle(
    const std::string& tagName,
    const std::string& id,
    const std::vector<std::string>& classes
) const
```

Calcula los estilos aplicables a un elemento.

---

## Layout System

### RenderTree

Árbol de renderizado que combina DOM y estilos CSS.

#### RenderNode

```cpp
struct RenderNode {
    DOMNode* domNode;
    std::map<std::string, std::string> computedStyle;
    LayoutBox layout;
    std::vector<std::shared_ptr<RenderNode>> children;
    RenderNode* parent;
    
    std::string GetStyleProperty(const std::string& property, 
                                 const std::string& defaultValue = "") const;
    uint32_t GetColorProperty(const std::string& property, 
                              uint32_t defaultColor = 0xFF000000) const;
    int GetIntProperty(const std::string& property, 
                       int defaultValue = 0) const;
}
```

#### LayoutBox

```cpp
struct LayoutBox {
    int x, y;                        // Posición
    int width, height;               // Dimensiones
    int marginTop, marginRight, marginBottom, marginLeft;
    int paddingTop, paddingRight, paddingBottom, paddingLeft;
    int borderWidth;
    
    int ContentWidth() const;
    int ContentHeight() const;
}
```

#### Methods

##### Build

```cpp
void Build(const std::shared_ptr<DOMNode>& domRoot, const CSSParser* cssParser)
```

Construye el árbol de renderizado desde el DOM y CSS.

##### CalculateLayout

```cpp
void CalculateLayout(int viewportWidth, int viewportHeight)
```

Calcula las posiciones y dimensiones de todos los elementos.

---

## Color Format

Los colores se representan como `uint32_t` en formato ARGB:

```
0xAARRGGBB
  ││││└└── Blue  (0-255)
  ││└└──── Green (0-255)
  └└────── Red   (0-255)
  Alpha (0-255, FF = opaque)
```

**Ejemplos:**
```cpp
0xFF000000  // Negro
0xFFFFFFFF  // Blanco
0xFFFF0000  // Rojo
0xFF00FF00  // Verde
0xFF0000FF  // Azul
```

---

## Complete Example

```cpp
#include "Application.h"

using namespace DesktopFramework;

int main() {
    // Crear aplicación
    Application app("API Demo");
    
    // Inicializar
    if (!app.Initialize(1024, 768)) {
        return 1;
    }
    
    // Configurar callbacks
    app.GetWindow()->SetCloseCallback([&app]() {
        app.Quit();
    });
    
    // HTML
    std::string html = R"(
        <html>
            <body>
                <div id="header">
                    <h1>API Demo</h1>
                </div>
                <div class="content">
                    <p>Esta es una demostración de la API.</p>
                </div>
            </body>
        </html>
    )";
    
    // CSS
    std::string css = R"(
        body {
            background-color: #f5f5f5;
            margin: 0;
            padding: 0;
        }
        
        #header {
            background-color: #333333;
            padding: 20px;
        }
        
        h1 {
            color: #ffffff;
            font-size: 32px;
            margin: 0;
        }
        
        .content {
            padding: 20px;
        }
        
        p {
            color: #333333;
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

---

## Platform-Specific Notes

### Windows
- Usa Win32 API para la gestión de ventanas
- Rendering con GDI
- Soporte nativo para transparencia

### Linux
- Usa X11 para la gestión de ventanas
- Requiere libX11-dev
- Rendering con XLib

### macOS
- Usa Cocoa framework (próximamente)
- Rendering con Core Graphics

---

## Performance Tips

1. **Minimize Reflows**: Evita cambiar estilos que afecten el layout frecuentemente
2. **Batch Updates**: Agrupa múltiples cambios antes de renderizar
3. **Use Clear()**: Llama a `Clear()` antes de cada frame
4. **Optimize CSS**: Selectores más específicos son más rápidos

---

## Error Handling

Todas las funciones que pueden fallar retornan `bool`:
- `true`: Éxito
- `false`: Error

Verifica siempre los valores de retorno:

```cpp
if (!app.Initialize(800, 600)) {
    std::cerr << "Failed to initialize!" << std::endl;
    return 1;
}
```

---

## Thread Safety

⚠️ **Advertencia**: La API no es thread-safe. Todas las llamadas deben hacerse desde el thread principal.

---

## Future API Changes

Las siguientes características están planeadas:

- Event system (mouse, keyboard)
- JavaScript integration
- Animation API
- More CSS properties
- File I/O helpers
- Image loading

Consulta el [ROADMAP](../README.md#roadmap) para más detalles.
