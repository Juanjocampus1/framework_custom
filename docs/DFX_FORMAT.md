# DFX File Format

**Desktop Framework XML (.dfx)** is a unified file format that combines HTML, CSS, and JavaScript logic in a single file.

## Overview

DFX files make it easy to write complete applications without managing multiple files. Everything you need is in one place.

## File Structure

```xml
<dfx version="1.0">
  <template>
    <!-- HTML content -->
  </template>
  
  <style>
    /* CSS styles */
  </style>
  
  <script>
    // JavaScript logic
  </script>
</dfx>
```

## Example DFX File

```xml
<dfx version="1.0">
  <template>
    <html>
      <body>
        <div id="app">
          <h1>Hello Desktop Framework!</h1>
          <button id="myBtn" class="btn">Click Me</button>
          <div id="output"></div>
        </div>
      </body>
    </html>
  </template>
  
  <style>
    body {
      margin: 0;
      padding: 20px;
      background-color: #282c34;
      color: #ffffff;
    }
    
    h1 {
      font-size: 32px;
      margin-bottom: 20px;
    }
    
    .btn {
      padding: 12px 24px;
      background-color: #61dafb;
      color: #282c34;
      border: none;
      font-size: 16px;
      cursor: pointer;
    }
    
    #output {
      margin-top: 20px;
      padding: 15px;
      background-color: #20232a;
      border: 1px solid #61dafb;
    }
  </style>
  
  <script>
    function handleClick() {
      const output = document.getElementById('output');
      output.textContent = 'Button clicked!';
    }
    
    document.getElementById('myBtn').addEventListener('click', handleClick);
  </script>
</dfx>
```

## Loading DFX Files

### Using DFXParser

```cpp
#include <Application.h>
#include <UIBuilder.h>

using namespace DesktopFramework;

int main() {
    Application app("DFX Demo");
    app.Initialize(800, 600);
    
    // Load DFX file
    DFXParser parser;
    if (parser.LoadFromFile("app.dfx")) {
        // Get content
        std::string html = parser.GetHTML();
        std::string css = parser.GetCSS();
        std::string script = parser.GetScript();
        
        // Load into application
        app.LoadHTMLString(html);
        app.GetRenderer()->LoadCSS(css);
        
        // Script will be executed once JS engine is integrated
        
        app.Run();
    }
    
    return 0;
}
```

## DFXParser API

### Loading Files

```cpp
DFXParser parser;

// Load from file
bool success = parser.LoadFromFile("path/to/file.dfx");

// Load from string
std::string dfxContent = "<dfx>...</dfx>";
success = parser.LoadFromString(dfxContent);
```

### Extracting Content

```cpp
// Get HTML
std::string html = parser.GetHTML();

// Get CSS
std::string css = parser.GetCSS();

// Get JavaScript
std::string script = parser.GetScript();

// Get DFX version
std::string version = parser.GetVersion();
```

### Error Handling

```cpp
DFXParser parser;
if (!parser.LoadFromFile("app.dfx")) {
    std::cerr << "Failed to load DFX file!" << std::endl;
    return 1;
}

// Check if sections exist
if (parser.GetHTML().empty()) {
    std::cerr << "No HTML template found!" << std::endl;
}
```

## Complete Example

### app.dfx
```xml
<dfx version="1.0">
  <template>
    <html>
      <body>
        <nav class="navbar">
          <div class="brand">My App</div>
          <div class="menu">
            <a href="#" class="active">Home</a>
            <a href="#">About</a>
            <a href="#">Contact</a>
          </div>
        </nav>
        
        <div class="container">
          <h1>Welcome!</h1>
          <p>This entire app is in one file.</p>
          
          <div class="demo">
            <input type="text" id="nameInput" placeholder="Your name" />
            <button id="greetBtn">Greet Me</button>
            <div id="greeting"></div>
          </div>
        </div>
      </body>
    </html>
  </template>
  
  <style>
    body {
      margin: 0;
      font-family: Arial, sans-serif;
      background-color: #f5f5f5;
    }
    
    .navbar {
      background-color: #282c34;
      padding: 15px 30px;
      color: white;
      display: flex;
    }
    
    .brand {
      font-size: 24px;
      font-weight: bold;
      margin-right: 30px;
    }
    
    .menu {
      display: flex;
      gap: 20px;
    }
    
    .menu a {
      color: #aaa;
      padding: 8px 16px;
    }
    
    .menu a.active {
      color: white;
      background-color: #3a3f47;
    }
    
    .container {
      max-width: 1000px;
      margin: 0 auto;
      padding: 40px 20px;
    }
    
    h1 {
      font-size: 36px;
      color: #333;
      margin-bottom: 10px;
    }
    
    p {
      font-size: 18px;
      color: #666;
    }
    
    .demo {
      margin-top: 40px;
      padding: 30px;
      background-color: white;
      border: 1px solid #ddd;
    }
    
    input {
      padding: 10px 15px;
      font-size: 16px;
      border: 1px solid #ccc;
      margin-right: 10px;
      width: 250px;
    }
    
    button {
      padding: 10px 20px;
      font-size: 16px;
      background-color: #61dafb;
      border: none;
      cursor: pointer;
    }
    
    #greeting {
      margin-top: 20px;
      padding: 15px;
      background-color: #e3f2fd;
      color: #1976d2;
      font-size: 18px;
    }
  </style>
  
  <script>
    function greet() {
      const name = document.getElementById('nameInput').value;
      const greeting = document.getElementById('greeting');
      
      if (name) {
        greeting.textContent = `Hello, ${name}! Welcome to Desktop Framework!`;
      } else {
        greeting.textContent = 'Please enter your name.';
      }
    }
    
    document.getElementById('greetBtn').addEventListener('click', greet);
    document.getElementById('nameInput').addEventListener('keypress', function(e) {
      if (e.key === 'Enter') {
        greet();
      }
    });
  </script>
</dfx>
```

### main.cpp
```cpp
#include <Application.h>
#include <UIBuilder.h>
#include <iostream>

using namespace DesktopFramework;

int main() {
    Application app("DFX Application");
    
    if (!app.Initialize(1200, 800)) {
        return 1;
    }
    
    DFXParser parser;
    if (!parser.LoadFromFile("app.dfx")) {
        std::cerr << "Failed to load app.dfx" << std::endl;
        return 1;
    }
    
    std::cout << "Loaded DFX v" << parser.GetVersion() << std::endl;
    
    app.LoadHTMLString(parser.GetHTML());
    app.GetRenderer()->LoadCSS(parser.GetCSS());
    
    std::cout << "App running..." << std::endl;
    app.Run();
    
    return 0;
}
```

## Advantages

### Single File Development
- Everything in one place
- Easy to share and distribute
- No build configuration needed

### Clear Structure
- Separate sections for HTML, CSS, JS
- XML format is familiar and readable
- Version tracking included

### Framework Integration
- Native support in Desktop Framework
- Seamless loading with DFXParser
- Future IDE integration planned

## Best Practices

### 1. Use Semantic Structure
```xml
<template>
  <html>
    <body>
      <header>...</header>
      <main>...</main>
      <footer>...</footer>
    </body>
  </html>
</template>
```

### 2. Organize CSS
```xml
<style>
  /* Layout */
  .container { ... }
  
  /* Components */
  .button { ... }
  
  /* Utilities */
  .text-center { ... }
</style>
```

### 3. Modular Scripts
```xml
<script>
  // Utilities
  function $(id) { return document.getElementById(id); }
  
  // Event handlers
  function handleClick() { ... }
  
  // Initialize
  function init() {
    $('btn').addEventListener('click', handleClick);
  }
  
  init();
</script>
```

## Current Limitations

- JavaScript execution requires JS engine (planned)
- No hot reloading yet (planned)
- No syntax highlighting in editors (plugin planned)

## Future Features

- Live reload on file change
- DFX template system
- Component imports
- TypeScript support
- VS Code extension for syntax highlighting

## Related

- [UIBuilder](UIBUILDER.md) - Build UIs programmatically
- [Components](COMPONENTS.md) - Pre-built UI components
- [Examples](../examples/) - Sample DFX files
