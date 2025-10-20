# Desktop Framework - Guía de Inicio Rápido

## Instalación

### Requisitos Previos

#### Windows
1. Instalar Visual Studio 2019 o superior
2. Instalar CMake desde https://cmake.org/download/
3. Asegurarse de tener el Windows SDK instalado

#### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install build-essential cmake libx11-dev
```

#### macOS
```bash
brew install cmake
# Xcode debe estar instalado
xcode-select --install
```

## Primera Aplicación

### Paso 1: Estructura del Proyecto

Crea la siguiente estructura:
```
mi-primera-app/
├── CMakeLists.txt
└── main.cpp
```

### Paso 2: CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.15)
project(MiPrimeraApp)

set(CMAKE_CXX_STANDARD 17)

# Añadir el framework
add_subdirectory(path/to/desktop-framework)

# Tu ejecutable
add_executable(MiPrimeraApp main.cpp)
target_link_libraries(MiPrimeraApp PRIVATE DesktopFramework)
```

### Paso 3: main.cpp

```cpp
#include "Application.h"
#include <iostream>

using namespace DesktopFramework;

int main() {
    Application app("Mi Primera App");
    
    if (!app.Initialize(800, 600)) {
        return 1;
    }
    
    std::string html = R"(
        <html>
            <body>
                <div id="container">
                    <h1>¡Bienvenido!</h1>
                    <p>Esta es tu primera aplicación.</p>
                </div>
            </body>
        </html>
    )";
    
    std::string css = R"(
        body {
            background-color: #282c34;
            margin: 0;
            padding: 40px;
        }
        
        #container {
            background-color: #ffffff;
            padding: 30px;
            border-width: 2px;
            border-color: #61dafb;
        }
        
        h1 {
            color: #61dafb;
            font-size: 36px;
        }
        
        p {
            color: #333333;
            font-size: 18px;
        }
    )";
    
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    app.Run();
    return 0;
}
```

### Paso 4: Compilar y Ejecutar

```bash
mkdir build
cd build
cmake ..
cmake --build .

# Windows
.\MiPrimeraApp.exe

# Linux/macOS
./MiPrimeraApp
```

## Conceptos Básicos

### Box Model

Todos los elementos siguen el modelo de cajas CSS:

```
┌─────────────────────────────────┐
│          Margin                 │
│  ┌───────────────────────────┐  │
│  │       Border              │  │
│  │  ┌─────────────────────┐  │  │
│  │  │     Padding         │  │  │
│  │  │  ┌───────────────┐  │  │  │
│  │  │  │   Content     │  │  │  │
│  │  │  └───────────────┘  │  │  │
│  │  └─────────────────────┘  │  │
│  └───────────────────────────┘  │
└─────────────────────────────────┘
```

### Display Types

- **block**: Elemento ocupa todo el ancho disponible
- **inline**: Elemento ocupa solo el ancho de su contenido

### Colores

Formatos soportados:
- Hexadecimal: `#ff0000`, `#f00`
- Nombres: `red`, `blue`, `green`, `white`, `black`
- RGB: `rgb(255, 0, 0)` (próximamente)

### Unidades

- `px`: Píxeles (único soportado actualmente)
- `%`: Porcentaje del contenedor padre

## Ejemplos Comunes

### Layout con Sidebar

```html
<div id="sidebar">
    <h2>Menú</h2>
    <div class="menu-item">Inicio</div>
    <div class="menu-item">Perfil</div>
    <div class="menu-item">Configuración</div>
</div>

<div id="main">
    <h1>Contenido Principal</h1>
    <p>Aquí va tu contenido</p>
</div>
```

```css
#sidebar {
    width: 200px;
    background-color: #2c3e50;
    padding: 20px;
}

.menu-item {
    padding: 10px;
    margin: 5px 0;
    background-color: #34495e;
    color: #ecf0f1;
}

#main {
    margin-left: 240px;
    padding: 20px;
}
```

### Tarjetas (Cards)

```html
<div class="card">
    <h3>Título de la Tarjeta</h3>
    <p>Descripción de la tarjeta</p>
</div>
```

```css
.card {
    background-color: #ffffff;
    padding: 20px;
    margin: 10px;
    border-width: 1px;
    border-color: #dddddd;
}

.card h3 {
    color: #2c3e50;
    margin: 0 0 10px 0;
}

.card p {
    color: #7f8c8d;
    margin: 0;
}
```

## Debugging

### Ver el DOM Tree

```cpp
auto parser = app.GetRenderer()->GetHTMLParser();
auto root = parser->GetRoot();
// Inspecciona root y sus hijos
```

### Ver Estilos Computados

```cpp
auto renderTree = app.GetRenderer()->GetRenderTree();
auto rootNode = renderTree->GetRoot();
// Inspecciona rootNode->computedStyle
```

## Próximos Pasos

1. Explora los ejemplos en la carpeta `examples/`
2. Lee la documentación completa en `docs/`
3. Prueba diferentes combinaciones de HTML/CSS
4. Contribuye al proyecto en GitHub

## Recursos

- [Documentación Completa](docs/API.md)
- [Ejemplos](examples/)
- [GitHub Issues](https://github.com/tuusuario/desktop-framework/issues)

¡Feliz desarrollo! 🚀
