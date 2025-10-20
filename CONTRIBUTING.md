# Contributing to Desktop Framework

¡Gracias por tu interés en contribuir! 🎉

## Cómo Contribuir

### Reportar Bugs

1. Verifica que el bug no haya sido reportado anteriormente
2. Abre un nuevo issue con:
   - Descripción clara del problema
   - Pasos para reproducir
   - Comportamiento esperado vs actual
   - Versión del framework
   - Sistema operativo

### Sugerir Features

1. Abre un issue describiendo:
   - El problema que resuelve
   - La solución propuesta
   - Alternativas consideradas
   - Ejemplos de uso

### Pull Requests

#### Proceso

1. Fork el repositorio
2. Crea una rama desde `main`:
   ```bash
   git checkout -b feature/mi-feature
   ```
3. Haz tus cambios
4. Asegúrate de que compila sin errores
5. Commit con mensajes descriptivos:
   ```bash
   git commit -m "Add: Nueva funcionalidad X"
   ```
6. Push a tu fork:
   ```bash
   git push origin feature/mi-feature
   ```
7. Abre un Pull Request

#### Guidelines

**Código:**
- Usa C++17
- Sigue el estilo existente
- Comenta código complejo
- Evita cambios de formato masivos

**Commits:**
- Mensajes en español o inglés
- Primera línea: resumen (< 50 chars)
- Línea en blanco
- Descripción detallada si es necesario

**Estructura:**
```
Add: Nueva funcionalidad
Fix: Corrección de bug
Update: Actualización de código existente
Refactor: Refactorización sin cambios funcionales
Docs: Solo documentación
Style: Cambios de formato
Test: Añadir o modificar tests
```

## Desarrollo

### Setup

```bash
# Clonar tu fork
git clone https://github.com/TU-USUARIO/desktop-framework.git
cd desktop-framework

# Añadir upstream
git remote add upstream https://github.com/ORIGINAL/desktop-framework.git

# Crear build
mkdir build && cd build
cmake ..
cmake --build .
```

### Testing

Antes de hacer un PR, verifica que:
1. El código compila sin warnings
2. Los ejemplos funcionan correctamente
3. No rompe funcionalidad existente

### Estructura del Código

```
include/          # Headers públicos
src/
  core/          # Clases principales
  window/        # Gestión de ventanas
  renderer/      # Motor de renderizado
  js_engine/     # JavaScript (futuro)
examples/        # Aplicaciones de ejemplo
docs/            # Documentación
```

## Áreas que Necesitan Ayuda

### Alta Prioridad
- [ ] Sistema de eventos (mouse/teclado)
- [ ] Soporte para más propiedades CSS
- [ ] Font rendering con FreeType
- [ ] Carga de imágenes (PNG, JPEG)

### Media Prioridad
- [ ] JavaScript engine integration
- [ ] Más selectores CSS
- [ ] Mejoras de performance
- [ ] Tests unitarios

### Baja Prioridad
- [ ] Flexbox layout
- [ ] Grid layout
- [ ] Animaciones CSS
- [ ] Soporte para más plataformas

## Estilo de Código

### Naming Conventions

```cpp
// Clases: PascalCase
class MyClass {};

// Métodos/Funciones: PascalCase
void DoSomething();

// Variables: camelCase
int myVariable = 0;

// Miembros privados: m_ prefix
class Example {
private:
    int m_privateVar;
};

// Constantes: UPPER_CASE
const int MAX_SIZE = 100;
```

### Formatting

```cpp
// Llaves en nueva línea (Allman style)
if (condition)
{
    // código
}

// Espacios alrededor de operadores
int result = a + b;

// Punteros/referencias alineados al tipo
int* ptr;
const std::string& ref;

// Indentación: 4 espacios
void Function()
{
    if (condition)
    {
        DoSomething();
    }
}
```

### Comments

```cpp
// Comentarios de una línea con //

/*
 * Comentarios de bloque con este formato
 * para múltiples líneas
 */

/**
 * @brief Descripción breve
 * @param name Descripción del parámetro
 * @return Descripción del retorno
 */
int Function(const std::string& name);
```

## Documentación

Si añades nuevas funciones públicas:
1. Documenta en el header
2. Actualiza docs/API.md
3. Añade ejemplos si es relevante

## Licencia

Al contribuir, aceptas que tus contribuciones se licencien bajo MIT.

## Preguntas

Si tienes dudas:
- Abre un issue con la etiqueta "question"
- Contacta a los maintainers

## Código de Conducta

Se espera que todos los contribuidores:
- Sean respetuosos
- Acepten críticas constructivas
- Se enfoquen en lo mejor para el proyecto
- Muestren empatía hacia otros miembros

---

¡Gracias por contribuir! 🚀
