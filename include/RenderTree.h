#pragma once

#include <memory>
#include <vector>
#include <map>
#include <string>
#include "HTMLParser.h"
#include "CSSParser.h"

namespace DesktopFramework {

struct LayoutBox {
    int x, y;
    int width, height;
    int marginTop, marginRight, marginBottom, marginLeft;
    int paddingTop, paddingRight, paddingBottom, paddingLeft;
    int borderWidth;
    
    LayoutBox() : x(0), y(0), width(0), height(0),
                  marginTop(0), marginRight(0), marginBottom(0), marginLeft(0),
                  paddingTop(0), paddingRight(0), paddingBottom(0), paddingLeft(0),
                  borderWidth(0) {}
    
    int ContentWidth() const { return width - paddingLeft - paddingRight - 2 * borderWidth; }
    int ContentHeight() const { return height - paddingTop - paddingBottom - 2 * borderWidth; }
};

struct RenderNode {
    DOMNode* domNode;
    std::map<std::string, std::string> computedStyle;
    LayoutBox layout;
    std::vector<std::shared_ptr<RenderNode>> children;
    RenderNode* parent;
    
    RenderNode() : domNode(nullptr), parent(nullptr) {}
    
    std::string GetStyleProperty(const std::string& property, const std::string& defaultValue = "") const {
        auto it = computedStyle.find(property);
        return (it != computedStyle.end()) ? it->second : defaultValue;
    }
    
    uint32_t GetColorProperty(const std::string& property, uint32_t defaultColor = 0xFF000000) const;
    int GetIntProperty(const std::string& property, int defaultValue = 0) const;
};

class RenderTree {
public:
    RenderTree();
    ~RenderTree();

    // Construir el render tree desde DOM y CSS
    void Build(const std::shared_ptr<DOMNode>& domRoot, const CSSParser* cssParser);
    
    // Calcular el layout (box model)
    void CalculateLayout(int viewportWidth, int viewportHeight);
    
    // Obtener el root del render tree
    std::shared_ptr<RenderNode> GetRoot() const { return m_root; }
    
    // Limpiar el árbol
    void Clear();

private:
    std::shared_ptr<RenderNode> m_root;
    
    std::shared_ptr<RenderNode> BuildRenderNode(
        DOMNode* domNode,
        const CSSParser* cssParser
    );
    
    void LayoutNode(RenderNode* node, int containingWidth);
    void CalculatePosition(RenderNode* node, int& cursorX, int& cursorY);
    
    bool IsDisplayNone(const RenderNode* node) const;
    std::string GetDisplayType(const RenderNode* node) const;
};

} // namespace DesktopFramework
