# Desktop Framework - Architecture Overview

## System Architecture

```
┌─────────────────────────────────────────────────────────────────────┐
│                          USER APPLICATION                           │
│                                                                     │
│  ┌──────────────────┐  ┌──────────────────┐  ┌──────────────────┐ │
│  │   HTML Content   │  │   CSS Styles     │  │   C++ Logic      │ │
│  │                  │  │                  │  │                  │ │
│  │  <html>          │  │  body {          │  │  int main() {    │ │
│  │    <body>        │  │    color: red;   │  │    app.Run();    │ │
│  │      <h1>Hi</h1> │  │  }               │  │  }               │ │
│  │    </body>       │  │                  │  │                  │ │
│  │  </html>         │  │                  │  │                  │ │
│  └──────────────────┘  └──────────────────┘  └──────────────────┘ │
└──────────────────┬──────────────────┬──────────────────┬───────────┘
                   │                  │                  │
                   ▼                  ▼                  ▼
┌─────────────────────────────────────────────────────────────────────┐
│                       FRAMEWORK API LAYER                           │
│                                                                     │
│  ┌──────────────────────────────────────────────────────────────┐  │
│  │                      Application                             │  │
│  │  • Initialize()  • Run()  • LoadHTML()  • LoadCSS()          │  │
│  └──────────────────────────────────────────────────────────────┘  │
│                                                                     │
│  ┌─────────────────────────┐    ┌──────────────────────────────┐  │
│  │        Window           │    │        Renderer              │  │
│  │  • Create()             │◄───┤  • LoadHTML()                │  │
│  │  • Show()               │    │  • LoadCSS()                 │  │
│  │  • SetTitle()           │    │  • Render()                  │  │
│  │  • Callbacks            │    │  • Present()                 │  │
│  └─────────────────────────┘    └──────────────────────────────┘  │
└──────────────────┬──────────────────────────────┬──────────────────┘
                   │                              │
                   ▼                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│                     RENDERING ENGINE                                │
│                                                                     │
│  ┌──────────────────┐  ┌──────────────────┐  ┌──────────────────┐ │
│  │   HTML Parser    │  │   CSS Parser     │  │   Render Tree    │ │
│  │                  │  │                  │  │                  │ │
│  │  String ────►    │  │  String ────►    │  │  DOM + CSS ──►   │ │
│  │  DOM Tree        │  │  Rules           │  │  Layout Nodes    │ │
│  │                  │  │  Specificity     │  │  Box Model       │ │
│  └──────────────────┘  └──────────────────┘  └──────────────────┘ │
│                                                                     │
│  ┌──────────────────────────────────────────────────────────────┐  │
│  │                      Layout Engine                           │  │
│  │  • Calculate dimensions (width, height)                      │  │
│  │  • Apply box model (margin, border, padding)                 │  │
│  │  • Position elements (x, y coordinates)                      │  │
│  │  • Handle display types (block, inline)                      │  │
│  └──────────────────────────────────────────────────────────────┘  │
│                                                                     │
│  ┌──────────────────────────────────────────────────────────────┐  │
│  │                      Paint System                            │  │
│  │  • Frame buffer management                                   │  │
│  │  • Draw primitives (rect, text, image)                       │  │
│  │  • Color blending                                            │  │
│  │  • Rasterization                                             │  │
│  └──────────────────────────────────────────────────────────────┘  │
└──────────────────────────────────┬──────────────────────────────────┘
                                   │
                                   ▼
┌─────────────────────────────────────────────────────────────────────┐
│                   PLATFORM ABSTRACTION LAYER                        │
│                                                                     │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐    │
│  │    Windows      │  │     Linux       │  │     macOS       │    │
│  │                 │  │                 │  │                 │    │
│  │  Win32 API      │  │  X11/Xlib       │  │  Cocoa          │    │
│  │  • CreateWindow │  │  • XCreateWin.. │  │  • NSWindow     │    │
│  │  • WndProc      │  │  • XNextEvent   │  │  • Events       │    │
│  │  • GDI          │  │  • XPutImage    │  │  • CoreGraphics │    │
│  └─────────────────┘  └─────────────────┘  └─────────────────┘    │
└─────────────────────────────────────────────────────────────────────┘
```

## Data Flow

### Loading HTML/CSS

```
User Code
   │
   │ LoadHTMLString("<html>...</html>")
   │ LoadCSS("body { color: red; }")
   ▼
Application
   │
   ├──► Renderer::LoadHTML()
   │       │
   │       ├──► HTMLParser::Parse()
   │       │       │
   │       │       ├──► Tokenize
   │       │       ├──► Build DOM Tree
   │       │       │      │
   │       │       │      ▼
   │       │       │   DOMNode Tree
   │       │       │   ├── <html>
   │       │       │       ├── <body>
   │       │       │           ├── <h1>
   │       │       │           └── text: "Hello"
   │       │       │
   │       │       └──► Return root node
   │       │
   │       └──► UpdateRenderTree()
   │
   └──► Renderer::LoadCSS()
           │
           ├──► CSSParser::Parse()
           │       │
           │       ├──► Parse selectors
           │       ├──► Parse declarations
           │       ├──► Calculate specificity
           │       │      │
           │       │      ▼
           │       │   CSSRule[]
           │       │   ├── h1 { color: blue; }
           │       │   └── .class { margin: 10px; }
           │       │
           │       └──► Return rules
           │
           └──► UpdateRenderTree()
```

### Rendering Frame

```
Application::Run()
   │
   │ [Main Loop]
   ├──► ProcessEvents()
   │
   ├──► Renderer::Clear()
   │       │
   │       └──► Fill frame buffer with white
   │
   ├──► Renderer::Render()
   │       │
   │       ├──► RenderTree::GetRoot()
   │       │
   │       ├──► For each node:
   │       │       │
   │       │       ├──► Get computed style
   │       │       ├──► Get layout (x, y, w, h)
   │       │       │
   │       │       ├──► DrawRect() - background
   │       │       ├──► DrawRect() - border
   │       │       ├──► DrawText() - content
   │       │       │
   │       │       └──► Recurse children
   │       │
   │       └──► Frame buffer updated
   │
   └──► Renderer::Present()
           │
           ├──► [Windows] StretchDIBits()
           ├──► [Linux]   XPutImage()
           └──► [macOS]   CGImageCreate()
                   │
                   ▼
              Screen updated!
```

## Component Interactions

```
┌─────────────┐
│ Application │
└──────┬──────┘
       │ owns
       ├──────────────┐
       │              │
       ▼              ▼
  ┌────────┐     ┌──────────┐
  │ Window │     │ Renderer │
  └────┬───┘     └────┬─────┘
       │              │ owns
       │              ├─────────────────────┐
       │              │                     │
       │              ▼                     ▼
       │         ┌───────────┐       ┌────────────┐
       │         │HTMLParser │       │ CSSParser  │
       │         └─────┬─────┘       └──────┬─────┘
       │               │                    │
       │               │ creates            │ creates
       │               ▼                    ▼
       │         ┌──────────┐         ┌──────────┐
       │         │ DOMNode  │         │ CSSRule  │
       │         └──────────┘         └──────────┘
       │                    │         │
       │                    └────┬────┘
       │                         │ uses
       │                         ▼
       │                  ┌─────────────┐
       │                  │ RenderTree  │
       │                  └──────┬──────┘
       │                         │ creates
       │                         ▼
       │                  ┌─────────────┐
       │                  │ RenderNode  │
       │                  │  + Layout   │
       │                  └─────────────┘
       │
       │ provides native handle
       └──────────────────────────────►
```

## Memory Management

```
Ownership Hierarchy:

Application
 │
 ├─ unique_ptr<Window>
 │   └─ Native window handle (HWND, Window, NSWindow*)
 │
 └─ unique_ptr<Renderer>
     │
     ├─ unique_ptr<HTMLParser>
     │   └─ shared_ptr<DOMNode> (root)
     │       └─ shared_ptr<DOMNode>[] (children) - recursive
     │
     ├─ unique_ptr<CSSParser>
     │   └─ vector<CSSRule>
     │
     ├─ unique_ptr<RenderTree>
     │   └─ shared_ptr<RenderNode> (root)
     │       └─ shared_ptr<RenderNode>[] (children) - recursive
     │
     └─ vector<uint32_t> frame_buffer
```

## Thread Model

```
Current (v1.0):
┌──────────────────────────────────┐
│        Main Thread               │
│                                  │
│  • Window creation               │
│  • Event processing              │
│  • HTML/CSS parsing              │
│  • Layout calculation            │
│  • Rendering                     │
│  • Frame presentation            │
└──────────────────────────────────┘

Future (v1.5+):
┌──────────────────────────────────┐
│        Main Thread               │
│  • Window/UI                     │
│  • Event dispatch                │
└─────────────┬────────────────────┘
              │
              ├──► Render Thread
              │    • Layout
              │    • Paint
              │    • Raster
              │
              ├──► Parser Thread
              │    • HTML parsing
              │    • CSS parsing
              │
              └──► JS Thread (v1.2+)
                   • JavaScript execution
                   • Event handlers
```

## Build System Flow

```
CMakeLists.txt (root)
   │
   ├──► Detect Platform
   │    ├─ Windows: Add Win32, GDI32
   │    ├─ Linux:   Add X11
   │    └─ macOS:   Add Cocoa
   │
   ├──► Compile Framework
   │    │
   │    ├──► src/core/Application.cpp
   │    ├──► src/window/Window.cpp
   │    ├──► src/renderer/Renderer.cpp
   │    ├──► src/renderer/HTMLParser.cpp
   │    ├──► src/renderer/CSSParser.cpp
   │    └──► src/renderer/RenderTree.cpp
   │    │
   │    └──► libDesktopFramework.a/.lib
   │
   └──► Build Examples
        │
        ├──► examples/basic_app.cpp
        ├──► examples/html_app.cpp
        └──► examples/full_app.cpp
        │
        └──► Link with DesktopFramework
             │
             ▼
        ┌─────────────────┐
        │ example_basic   │
        │ example_html    │
        │ example_full    │
        └─────────────────┘
```

## File Structure

```
framework-custom/
│
├── include/                    # Public headers
│   ├── Application.h          # Main app class
│   ├── Window.h               # Window management
│   ├── Renderer.h             # Rendering engine
│   ├── HTMLParser.h           # HTML parser
│   ├── CSSParser.h            # CSS parser
│   └── RenderTree.h           # Render tree
│
├── src/                       # Implementation
│   ├── core/
│   │   └── Application.cpp
│   ├── window/
│   │   └── Window.cpp
│   └── renderer/
│       ├── Renderer.cpp
│       ├── HTMLParser.cpp
│       ├── CSSParser.cpp
│       └── RenderTree.cpp
│
├── examples/                  # Example apps
│   ├── basic_app.cpp
│   ├── html_app.cpp
│   └── full_app.cpp
│
├── docs/                      # Documentation
│   ├── API.md
│   ├── QUICKSTART.md
│   └── ...
│
├── CMakeLists.txt            # Build configuration
├── README.md                  # Project overview
└── ...
```

## Future Architecture (v2.0)

```
┌─────────────────────────────────────────────────────────────────┐
│                        User Application                         │
│   HTML + CSS + JavaScript + C++ Native Code                    │
└────────────────────────┬────────────────────────────────────────┘
                         │
┌────────────────────────▼────────────────────────────────────────┐
│                    Framework Core                               │
│  ┌─────────────┐  ┌──────────┐  ┌─────────────┐               │
│  │ Application │  │  Window  │  │  Renderer   │               │
│  └─────────────┘  └──────────┘  └─────────────┘               │
└────────────────────────┬────────────────────────────────────────┘
                         │
┌────────────────────────▼────────────────────────────────────────┐
│                  JavaScript Engine                              │
│  ┌──────────────────────────────────────────────────────────┐  │
│  │  QuickJS / V8                                            │  │
│  │  • DOM API  • Events  • Timers  • Fetch                 │  │
│  └──────────────────────────────────────────────────────────┘  │
└────────────────────────┬────────────────────────────────────────┘
                         │
┌────────────────────────▼────────────────────────────────────────┐
│                  Rendering Engine                               │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐       │
│  │  Parser  │  │  Layout  │  │  Paint   │  │  Raster  │       │
│  │ HTML/CSS │  │ Flexbox  │  │ OpenGL   │  │  GPU     │       │
│  └──────────┘  └──────────┘  └──────────┘  └──────────┘       │
└────────────────────────┬────────────────────────────────────────┘
                         │
┌────────────────────────▼────────────────────────────────────────┐
│              Platform Abstraction Layer                         │
│    Windows  │  Linux  │  macOS  │  Android  │  iOS             │
└─────────────────────────────────────────────────────────────────┘
```

---

This architecture provides:
- ✅ Clear separation of concerns
- ✅ Platform independence
- ✅ Extensibility
- ✅ Performance optimization opportunities
- ✅ Future-proof design
