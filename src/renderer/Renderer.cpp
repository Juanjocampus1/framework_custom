#include "../include/Renderer.h"
#include "../include/Window.h"
#include "../include/RenderTree.h"
#include <iostream>
#include <algorithm>

#ifdef _WIN32
    #include <windows.h>
#endif

namespace DesktopFramework {

Renderer::Renderer(Window* window)
    : m_window(window), m_bufferWidth(0), m_bufferHeight(0) {
    m_htmlParser = std::make_unique<HTMLParser>();
    m_cssParser = std::make_unique<CSSParser>();
    m_renderTree = std::make_unique<RenderTree>();
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize() {
    std::cout << "Initializing renderer..." << std::endl;
    
    int width = m_window->GetWidth();
    int height = m_window->GetHeight();
    
    InitializeFrameBuffer(width, height);
    
    std::cout << "Renderer initialized successfully!" << std::endl;
    return true;
}

void Renderer::Shutdown() {
    m_frameBuffer.clear();
}

void Renderer::InitializeFrameBuffer(int width, int height) {
    m_bufferWidth = width;
    m_bufferHeight = height;
    m_frameBuffer.resize(width * height, 0xFFFFFFFF); // White background
}

void Renderer::Clear() {
    std::fill(m_frameBuffer.begin(), m_frameBuffer.end(), 0xFFFFFFFF);
}

bool Renderer::LoadHTML(const std::string& htmlContent) {
    std::cout << "Loading HTML..." << std::endl;
    
    auto domRoot = m_htmlParser->Parse(htmlContent);
    if (!domRoot) {
        std::cerr << "Failed to parse HTML!" << std::endl;
        return false;
    }
    
    UpdateRenderTree();
    
    std::cout << "HTML loaded successfully!" << std::endl;
    return true;
}

bool Renderer::LoadCSS(const std::string& cssContent) {
    std::cout << "Loading CSS..." << std::endl;
    
    m_cssParser->Parse(cssContent);
    UpdateRenderTree();
    
    std::cout << "CSS loaded successfully!" << std::endl;
    return true;
}

void Renderer::UpdateRenderTree() {
    auto domRoot = m_htmlParser->GetRoot();
    if (domRoot) {
        m_renderTree->Build(domRoot, m_cssParser.get());
        m_renderTree->CalculateLayout(m_bufferWidth, m_bufferHeight);
    }
}

void Renderer::Render() {
    auto root = m_renderTree->GetRoot();
    if (root) {
        for (const auto& child : root->children) {
            RenderNodeElement(child.get());
        }
    }
}

void Renderer::RenderNodeElement(const RenderNode* node) {
    if (!node || !node->domNode) {
        return;
    }
    
    const auto& layout = node->layout;
    
    // Renderizar el fondo
    uint32_t bgColor = node->GetColorProperty("background-color", 0x00FFFFFF);
    if ((bgColor & 0xFF000000) != 0) { // Si no es transparente
        DrawRect(layout.x, layout.y, layout.width, layout.height, bgColor);
    }
    
    // Renderizar el borde
    if (layout.borderWidth > 0) {
        uint32_t borderColor = node->GetColorProperty("border-color", 0xFF000000);
        // Top
        DrawRect(layout.x, layout.y, layout.width, layout.borderWidth, borderColor);
        // Bottom
        DrawRect(layout.x, layout.y + layout.height - layout.borderWidth, 
                layout.width, layout.borderWidth, borderColor);
        // Left
        DrawRect(layout.x, layout.y, layout.borderWidth, layout.height, borderColor);
        // Right
        DrawRect(layout.x + layout.width - layout.borderWidth, layout.y, 
                layout.borderWidth, layout.height, borderColor);
    }
    
    // Renderizar texto
    if (node->domNode->type == NodeType::Text) {
        uint32_t textColor = node->GetColorProperty("color", 0xFF000000);
        int fontSize = node->GetIntProperty("font-size", 16);
        
        this->RenderText(node->domNode->textContent, 
                layout.x + layout.paddingLeft,
                layout.y + layout.paddingTop,
                textColor, fontSize);
    }
    
    // Renderizar hijos
    for (const auto& child : node->children) {
        RenderNodeElement(child.get());
    }
}

void Renderer::DrawRect(int x, int y, int width, int height, uint32_t color) {
    for (int py = y; py < y + height && py < m_bufferHeight; py++) {
        for (int px = x; px < x + width && px < m_bufferWidth; px++) {
            if (px >= 0 && py >= 0) {
                m_frameBuffer[py * m_bufferWidth + px] = color;
            }
        }
    }
}

void Renderer::RenderText(const std::string& text, int x, int y, uint32_t color, int fontSize) {
#ifdef _WIN32
    // Usar GDI para renderizar texto real en Windows
    HWND hwnd = (HWND)m_window->GetNativeWindow();
    if (!hwnd || text.empty()) return;
    
    HDC hdc = GetDC(hwnd);
    if (!hdc) return;
    
    // Crear DC en memoria para dibujar
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBitmap = CreateCompatibleBitmap(hdc, m_bufferWidth, m_bufferHeight);
    SelectObject(memDC, memBitmap);
    
    // Crear fuente
    HFONT hFont = CreateFont(
        fontSize,                   // altura
        0,                          // ancho (auto)
        0, 0,                       // ángulos
        FW_NORMAL,                  // peso
        FALSE, FALSE, FALSE,        // italic, underline, strikeout
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        "Segoe UI"                  // fuente moderna
    );
    
    SelectObject(memDC, hFont);
    SetTextColor(memDC, RGB(
        (color >> 16) & 0xFF,  // R
        (color >> 8) & 0xFF,   // G
        color & 0xFF           // B
    ));
    SetBkMode(memDC, TRANSPARENT);
    
    // Dibujar texto en el DC
    TextOutA(memDC, x, y, text.c_str(), text.length());
    
    // Copiar píxeles del DC al framebuffer
    for (int py = y; py < y + fontSize + 5 && py < m_bufferHeight; py++) {
        for (int px = x; px < x + (int)(text.length() * fontSize) && px < m_bufferWidth; px++) {
            if (px >= 0 && py >= 0) {
                COLORREF pixel = GetPixel(memDC, px, py);
                if (pixel != CLR_INVALID && pixel != RGB(0, 0, 0)) {
                    uint32_t pixelColor = 
                        0xFF000000 |
                        (GetRValue(pixel) << 16) |
                        (GetGValue(pixel) << 8) |
                        GetBValue(pixel);
                    m_frameBuffer[py * m_bufferWidth + px] = pixelColor;
                }
            }
        }
    }
    
    DeleteObject(hFont);
    DeleteObject(memBitmap);
    DeleteDC(memDC);
    ReleaseDC(hwnd, hdc);
#else
    // Linux/X11 - usar XDrawString
    // TODO: Implementar para X11
    int charWidth = fontSize / 2;
    int cursorX = x;
    for (char c : text) {
        if (c != ' ') {
            this->DrawRect(cursorX, y, charWidth, fontSize, color);
        }
        cursorX += charWidth + 2;
    }
#endif
}

void Renderer::DrawImage(const std::string& path, int x, int y, int width, int height) {
    // TODO: Implementar carga de imágenes (stb_image, etc.)
    this->DrawRect(x, y, width, height, 0xFFCCCCCC); // Placeholder gris
}

void Renderer::Present() {
#ifdef _WIN32
    // Copiar el frame buffer a la ventana usando GDI
    HWND hwnd = (HWND)m_window->GetNativeWindow();
    if (!hwnd) {
        return;
    }
    
    HDC hdc = GetDC(hwnd);
    if (!hdc) {
        return;
    }
    
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = m_bufferWidth;
    bmi.bmiHeader.biHeight = -m_bufferHeight; // Top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    
    StretchDIBits(hdc,
                  0, 0, m_bufferWidth, m_bufferHeight,
                  0, 0, m_bufferWidth, m_bufferHeight,
                  m_frameBuffer.data(),
                  &bmi,
                  DIB_RGB_COLORS,
                  SRCCOPY);
    
    ReleaseDC(hwnd, hdc);
#elif defined(__linux__)
    // TODO: Implementar para X11
#endif
}

} // namespace DesktopFramework
