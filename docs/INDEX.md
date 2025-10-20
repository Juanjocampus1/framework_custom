# Desktop Framework Documentation Index

Welcome to the Desktop Framework documentation! This guide will help you find the information you need.

## 📖 Documentation Structure

### Getting Started

1. **[README](../README.md)** - Project overview and quick introduction
2. **[Quick Start](QUICKSTART.md)** - Get up and running in 5 minutes
3. **[Getting Started](GETTING_STARTED.md)** - Comprehensive beginner's guide
4. **[Build Guide](BUILD.md)** - Platform-specific build instructions

### Core Documentation

5. **[API Reference](API.md)** - Complete API documentation for all classes
6. **[Architecture](ARCHITECTURE.md)** - System design and internal structure
7. **[Project Summary](PROJECT_SUMMARY.md)** - High-level project overview

### 🆕 New Features (v1.0)

8. **[Component System](COMPONENTS.md)** - Pre-built UI components
   - Button, Input, Card, Container, Navbar, Modal, Alert, Form
   - Complete API reference
   - Usage examples

9. **[UI Builder](UIBUILDER.md)** - Fluent API for rapid development
   - UIBuilder fluent interface
   - ThemeBuilder with 5 themes
   - CSSHelper utilities
   - Best practices

10. **[DFX File Format](DFX_FORMAT.md)** - Unified file format
    - HTML + CSS + JavaScript in one file
    - DFXParser usage
    - Complete examples
    - File structure

### Development

11. **[Contributing](CONTRIBUTING.md)** - How to contribute to the project
12. **[Roadmap](ROADMAP.md)** - Future plans and features

## 🚀 Quick Navigation

### I want to...

#### Learn the Basics
- **Build my first app** → [Quick Start](QUICKSTART.md)
- **Understand the architecture** → [Architecture](ARCHITECTURE.md)
- **See code examples** → [Examples Directory](../examples/)

#### Use New Features
- **Create UI components** → [Component System](COMPONENTS.md)
- **Build UIs quickly** → [UI Builder](UIBUILDER.md)
- **Write apps in one file** → [DFX Format](DFX_FORMAT.md)
- **Apply themes** → [UI Builder - Themes](UIBUILDER.md#themebuilder)

#### Advanced Topics
- **Understand the API** → [API Reference](API.md)
- **Learn about rendering** → [Architecture - Rendering](ARCHITECTURE.md)
- **Contribute code** → [Contributing](CONTRIBUTING.md)

## 📚 Documentation by Component

### Application Layer
- [Application Class](API.md#application-class)
- [Window Management](API.md#window-class)
- [Event System](API.md#event-system) (coming soon)

### Rendering Engine
- [Renderer Class](API.md#renderer-class)
- [HTML Parser](API.md#htmlparser-class)
- [CSS Parser](API.md#cssparser-class)
- [Render Tree](API.md#rendertree-class)

### 🆕 UI Components
- [Button Component](COMPONENTS.md#button)
- [Input Component](COMPONENTS.md#input)
- [Card Component](COMPONENTS.md#card)
- [Container Component](COMPONENTS.md#container)
- [Navbar Component](COMPONENTS.md#navbar)
- [Alert Component](COMPONENTS.md#alert)
- [Modal Component](COMPONENTS.md#modal)
- [Form Component](COMPONENTS.md#form)

### 🆕 Builders & Helpers
- [UIBuilder](UIBUILDER.md#uibuilder-class)
- [DFXParser](DFX_FORMAT.md#dfxparser-api)
- [ThemeBuilder](UIBUILDER.md#themebuilder)
- [CSSHelper](UIBUILDER.md#csshelper)

## 📋 Examples

All examples are in the [`examples/`](../examples/) directory:

### Basic Examples
- `basic_app.cpp` - Simple window with HTML/CSS
- `html_app.cpp` - Advanced HTML/CSS features
- `full_app.cpp` - Complete application layout

### 🆕 New Examples
- `components_app.cpp` - Using the component system
- `builder_app.cpp` - UIBuilder fluent API demo
- `dfx_app.cpp` - Loading .dfx files
- `demo.dfx` - Example DFX file

## 🔧 Build & Run

```bash
# Configure
cmake -B build -DBUILD_EXAMPLES=ON

# Build
cmake --build build --config Release

# Run examples
./build/examples/example_basic
./build/examples/example_components
./build/examples/example_builder
./build/examples/example_dfx
```

## 📊 Feature Matrix

| Feature | Status | Documentation |
|---------|--------|---------------|
| HTML Parsing | ✅ Complete | [API](API.md#htmlparser-class) |
| CSS Parsing | ✅ Complete | [API](API.md#cssparser-class) |
| Box Model | ✅ Complete | [Architecture](ARCHITECTURE.md) |
| Win32 Support | ✅ Complete | [Build](BUILD.md#windows) |
| X11 Support | ✅ Complete | [Build](BUILD.md#linux) |
| Component System | ✅ Complete | [Components](COMPONENTS.md) |
| UI Builder | ✅ Complete | [UI Builder](UIBUILDER.md) |
| DFX Format | ✅ Complete | [DFX Format](DFX_FORMAT.md) |
| Themes | ✅ Complete | [UI Builder](UIBUILDER.md#themebuilder) |
| Event System | 🚧 In Progress | Coming in v1.1 |
| JavaScript | 📅 Planned | Coming in v1.2 |
| Flexbox | 📅 Planned | Coming in v2.0 |

## 🆘 Need Help?

### Common Issues
1. **Build fails** → Check [Build Guide](BUILD.md)
2. **App doesn't run** → See [Quick Start](QUICKSTART.md)
3. **Components not working** → Read [Component Guide](COMPONENTS.md)
4. **DFX file errors** → Check [DFX Format](DFX_FORMAT.md)

### Resources
- 📖 Read the [API Reference](API.md)
- 💡 Check [Examples](../examples/)
- 🐛 Report issues on GitHub
- 💬 Join our community (coming soon)

## 📝 Documentation Updates

This documentation was last updated for **Desktop Framework v1.0.0**.

### What's New in v1.0.0
- Component system with 7+ components
- UIBuilder fluent API
- DFX unified file format
- ThemeBuilder with 5 themes
- CSSHelper utilities
- 3 new example applications
- Comprehensive documentation

### Upcoming Documentation
- Event system guide (v1.1)
- JavaScript integration (v1.2)
- Advanced layout guide (v2.0)
- Plugin development guide

## 🤝 Contributing to Documentation

Found an error or want to improve the docs? See [Contributing Guide](CONTRIBUTING.md).

---

**Happy coding with Desktop Framework!** 🚀
