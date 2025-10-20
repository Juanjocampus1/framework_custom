# Desktop Framework - Getting Started Guide

## 🚀 Quick Start (5 minutos)

### Para Windows (PowerShell)

```powershell
# 1. Verificar requisitos
cmake --version          # Debe ser 3.15+
cl                       # Verifica Visual Studio

# 2. Navegar al proyecto
cd c:\Users\CampusFP\Desktop\daw\framework-custom

# 3. Build automático
.\build.ps1

# 4. Ejecutar ejemplo
.\build\examples\Release\example_basic.exe
```

### Para Linux/macOS (Bash)

```bash
# 1. Instalar dependencias (Ubuntu/Debian)
sudo apt-get update
sudo apt-get install build-essential cmake libx11-dev

# 2. Navegar al proyecto
cd ~/framework-custom

# 3. Build automático
chmod +x build.sh
./build.sh

# 4. Ejecutar ejemplo
./build/examples/example_basic
```

---

## 📖 Tutorial Paso a Paso

### Paso 1: Verificar el Entorno

#### Windows
Necesitas:
- Visual Studio 2019+ con "Desktop development with C++"
- CMake 3.15+
- Windows 10 SDK

Verifica:
```powershell
# PowerShell
cmake --version
# Debe mostrar: cmake version 3.15.0 o superior

# Verificar Visual Studio
ls "C:\Program Files (x86)\Microsoft Visual Studio"
# Debe mostrar tu versión de VS
```

#### Linux
```bash
# Verificar GCC
gcc --version
# Necesitas GCC 7+

# Verificar CMake
cmake --version
# Necesitas CMake 3.15+

# Verificar X11
dpkg -l | grep libx11-dev
# Debe aparecer si está instalado
```

### Paso 2: Compilar el Framework

#### Opción A: Script Automático (Recomendado)

**Windows:**
```powershell
# Build Release (optimizado)
.\build.ps1

# Build Debug (con símbolos)
.\build.ps1 -Config Debug

# Clean y rebuild
.\build.ps1 -Clean

# Build y ejecutar ejemplo
.\build.ps1 -Run -Example basic
```

**Linux/macOS:**
```bash
# Build Release
./build.sh

# Build Debug
./build.sh --debug

# Clean y rebuild
./build.sh --clean

# Build y ejecutar ejemplo
./build.sh --run --example basic
```

#### Opción B: Manual con CMake

```bash
# Crear directorio de build
mkdir build
cd build

# Configurar
# Windows (Visual Studio):
cmake .. -G "Visual Studio 16 2019" -A x64

# Linux/macOS:
cmake .. -DCMAKE_BUILD_TYPE=Release

# Compilar
# Windows:
cmake --build . --config Release

# Linux/macOS:
make -j4

# Volver al root
cd ..
```

### Paso 3: Verificar la Compilación

Después de compilar, deberías tener:

```
build/
├── libDesktopFramework.a (o .lib en Windows)
└── examples/
    ├── example_basic.exe (o sin .exe en Linux)
    ├── example_html.exe
    └── example_full.exe
```

Verifica:
```powershell
# Windows
ls build\examples\Release\*.exe

# Linux/macOS
ls -lh build/examples/example_*
```

### Paso 4: Ejecutar los Ejemplos

#### Ejemplo 1: Basic Window

**Windows:**
```powershell
.\build\examples\Release\example_basic.exe
```

**Linux/macOS:**
```bash
./build/examples/example_basic
```

Deberías ver:
- Una ventana de 800x600 píxeles
- Título "Basic Window Example"
- Contenido HTML renderizado con estilos CSS

#### Ejemplo 2: HTML & CSS Demo

**Windows:**
```powershell
.\build\examples\Release\example_html.exe
```

**Linux/macOS:**
```bash
./build/examples/example_html
```

Deberías ver:
- Una ventana de 1024x768 píxeles
- Diseño tipo VS Code (tema oscuro)
- Múltiples secciones con estilos

#### Ejemplo 3: Full Application

**Windows:**
```powershell
.\build\examples\Release\example_full.exe
```

**Linux/macOS:**
```bash
./build/examples/example_full
```

Deberías ver:
- Aplicación completa con sidebar
- Toolbar y content area
- Status bar
- Tema tipo GitHub Dark

---

## 🎨 Tu Primera Aplicación

### Paso 1: Crear el Archivo

Crea `mi_app.cpp`:

```cpp
#include "Application.h"
#include <iostream>

using namespace DesktopFramework;

int main() {
    std::cout << "Iniciando mi aplicación..." << std::endl;
    
    // Crear aplicación
    Application app("Mi Primera App");
    
    // Inicializar ventana
    if (!app.Initialize(900, 700)) {
        std::cerr << "Error al inicializar!" << std::endl;
        return 1;
    }
    
    // HTML
    std::string html = R"(
        <html>
            <body>
                <div id="header">
                    <h1>Mi Aplicación</h1>
                    <p>Creada con Desktop Framework</p>
                </div>
                <div class="content">
                    <h2>Bienvenido!</h2>
                    <p>Esta es mi primera aplicación de escritorio.</p>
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
            background-color: #4CAF50;
            padding: 30px;
            color: white;
        }
        
        h1 {
            margin: 0;
            font-size: 36px;
        }
        
        p {
            margin: 10px 0 0 0;
            font-size: 18px;
        }
        
        .content {
            padding: 30px;
        }
        
        h2 {
            color: #333;
            font-size: 28px;
        }
    )";
    
    // Cargar contenido
    app.LoadHTMLString(html);
    app.GetRenderer()->LoadCSS(css);
    
    std::cout << "Aplicación ejecutándose..." << std::endl;
    std::cout << "Cierra la ventana para salir." << std::endl;
    
    // Ejecutar
    app.Run();
    
    std::cout << "Aplicación cerrada." << std::endl;
    return 0;
}
```

### Paso 2: Compilar tu App

#### Opción A: Añadir a CMake

Edita `examples/CMakeLists.txt` y añade:

```cmake
# Mi aplicación
add_executable(mi_app mi_app.cpp)
target_link_libraries(mi_app PRIVATE DesktopFramework)
```

Luego compila:
```bash
cd build
cmake ..
cmake --build . --config Release
```

#### Opción B: Compilar Manualmente

**Windows:**
```powershell
# Desde el root del proyecto
cd build
cl ..\examples\mi_app.cpp /I..\include /link DesktopFramework.lib user32.lib gdi32.lib /OUT:mi_app.exe
```

**Linux:**
```bash
# Desde el root del proyecto
cd build
g++ ../examples/mi_app.cpp -I../include -L. -lDesktopFramework -lX11 -o mi_app
```

### Paso 3: Ejecutar

```bash
# Windows
.\build\mi_app.exe

# Linux/macOS
./build/mi_app
```

---

## 🔧 Desarrollo con VS Code

### 1. Abrir el Proyecto

```bash
code c:\Users\CampusFP\Desktop\daw\framework-custom
```

### 2. Instalar Extensiones Recomendadas

- C/C++ (Microsoft)
- CMake Tools
- CMake

### 3. Configurar y Compilar

1. Presiona `Ctrl+Shift+P`
2. Escribe "CMake: Configure"
3. Selecciona tu compilador
4. Presiona `F7` para compilar

### 4. Ejecutar y Depurar

1. Presiona `F5` para debug
2. O usa `Ctrl+Shift+P` → "Tasks: Run Task" → "Build and Run"

### 5. Tareas Disponibles

- `CMake: Configure` - Configurar proyecto
- `CMake: Build` - Compilar (Debug)
- `CMake: Build Release` - Compilar (Release)
- `Run: Basic Example` - Ejecutar ejemplo básico

---

## 🐛 Troubleshooting

### Error: CMake no encontrado

**Solución:**
```bash
# Windows (con Chocolatey)
choco install cmake

# Linux
sudo apt-get install cmake

# macOS
brew install cmake
```

### Error: "Cannot find Visual Studio"

**Solución Windows:**
1. Abre Visual Studio Installer
2. Modifica tu instalación
3. Marca "Desktop development with C++"
4. Instala

### Error: "X11 not found"

**Solución Linux:**
```bash
sudo apt-get install libx11-dev libxrandr-dev
```

### Error: Compilación falla con errores C++17

**Solución:**
```bash
# Verifica tu compilador
gcc --version  # Necesitas GCC 7+

# Actualiza GCC
sudo apt-get install gcc-9 g++-9

# Usa el nuevo compilador
export CC=gcc-9
export CXX=g++-9
```

### La ventana no se muestra

**Posibles causas:**
1. Error en Initialize() - Revisa el return value
2. Error en el código HTML/CSS
3. Problemas con el sistema de ventanas

**Debug:**
```cpp
if (!app.Initialize(800, 600)) {
    std::cerr << "Initialize failed!" << std::endl;
    return 1;  // Verifica este mensaje
}
```

### Los ejemplos no se ejecutan

**Windows:**
```powershell
# Asegúrate de estar en la carpeta correcta
cd build\examples\Release
.\example_basic.exe
```

**Linux:**
```bash
# Asegúrate de tener permisos
chmod +x build/examples/example_basic
./build/examples/example_basic
```

---

## 📚 Próximos Pasos

### 1. Lee la Documentación
- [README.md](README.md) - Overview del proyecto
- [API.md](docs/API.md) - Referencia completa de la API
- [QUICKSTART.md](docs/QUICKSTART.md) - Guía de inicio rápido

### 2. Explora los Ejemplos
- `examples/basic_app.cpp` - Ventana simple
- `examples/html_app.cpp` - HTML/CSS avanzado
- `examples/full_app.cpp` - Aplicación completa

### 3. Experimenta
- Modifica los ejemplos
- Crea tus propias aplicaciones
- Prueba diferentes estilos CSS

### 4. Contribuye
- Reporta bugs en GitHub
- Sugiere features
- Envía Pull Requests

---

## 🎓 Recursos de Aprendizaje

### HTML/CSS
Si eres nuevo en HTML/CSS:
- [MDN Web Docs](https://developer.mozilla.org/es/)
- [W3Schools](https://www.w3schools.com/)

### C++
Si necesitas refrescar C++:
- [LearnCpp.com](https://www.learncpp.com/)
- [C++ Reference](https://en.cppreference.com/)

### CMake
Para entender el build system:
- [CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/)

---

## 💬 Obtener Ayuda

### Documentación
1. Lee [docs/API.md](docs/API.md)
2. Revisa los ejemplos
3. Consulta [BUILD.md](BUILD.md)

### Comunidad
1. Abre un Issue en GitHub
2. Únete a nuestro Discord (próximamente)
3. Pregunta en Stack Overflow con tag `desktop-framework`

### Contacto Directo
- GitHub Issues: Para bugs y features
- GitHub Discussions: Para preguntas generales
- Email: [tu email] (para asuntos privados)

---

## ✅ Checklist de Éxito

Marca cuando completes:

- [ ] Compilar el framework sin errores
- [ ] Ejecutar los 3 ejemplos
- [ ] Crear tu primera aplicación
- [ ] Modificar HTML/CSS y ver los cambios
- [ ] Entender la arquitectura básica
- [ ] Leer la documentación de la API
- [ ] Experimentar con diferentes estilos
- [ ] (Opcional) Contribuir al proyecto

---

¡Felicidades! Ahora estás listo para crear increíbles aplicaciones de escritorio. 🎉

**Siguiente:** Lee [QUICKSTART.md](docs/QUICKSTART.md) para conceptos avanzados.
