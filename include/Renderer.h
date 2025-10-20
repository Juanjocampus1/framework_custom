#pragma once

#include <string>
#include <memory>
#include <vector>
#include "HTMLParser.h"
#include "CSSParser.h"

namespace DesktopFramework {

// Forward declarations
class Window;
struct RenderNode;
class RenderTree;

class Renderer {
public:
    Renderer(Window* window);
    ~Renderer();

    bool Initialize();
    void Shutdown();
    
    // Renderizar el contenido
    void Render();
    
    // Limpiar el buffer
    void Clear();
    
    // Cargar y parsear HTML
    bool LoadHTML(const std::string& htmlContent);
    
    // Cargar y parsear CSS
    bool LoadCSS(const std::string& cssContent);
    
    // Actualizar el árbol de renderizado
    void UpdateRenderTree();
    
    // Dibujar primitivas básicas
    void DrawRect(int x, int y, int width, int height, uint32_t color);
    void RenderText(const std::string& text, int x, int y, uint32_t color, int fontSize);
    void DrawImage(const std::string& path, int x, int y, int width, int height);
    
    // Presente el frame buffer
    void Present();

private:
    Window* m_window;
    std::unique_ptr<HTMLParser> m_htmlParser;
    std::unique_ptr<CSSParser> m_cssParser;
    std::unique_ptr<RenderTree> m_renderTree;
    
    // Frame buffer (RGBA)
    std::vector<uint32_t> m_frameBuffer;
    int m_bufferWidth;
    int m_bufferHeight;
    
    void InitializeFrameBuffer(int width, int height);
    void RenderNodeElement(const RenderNode* node);
    void ApplyStyles(RenderNode* node);
};

} // namespace DesktopFramework
