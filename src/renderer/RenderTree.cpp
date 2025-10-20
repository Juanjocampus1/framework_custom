#include "../include/RenderTree.h"
#include <sstream>
#include <algorithm>

namespace DesktopFramework {

uint32_t RenderNode::GetColorProperty(const std::string& property, uint32_t defaultColor) const {
    auto it = computedStyle.find(property);
    if (it == computedStyle.end()) {
        return defaultColor;
    }
    
    std::string value = it->second;
    
    // Parse color (simplified)
    if (value[0] == '#') {
        // Hex color
        std::string hex = value.substr(1);
        uint32_t color = std::stoul(hex, nullptr, 16);
        
        if (hex.length() == 6) {
            // RGB -> ARGB
            color = 0xFF000000 | color;
        }
        
        return color;
    } else if (value.substr(0, 3) == "rgb") {
        // rgb(r, g, b) - simplified parsing
        // TODO: Implementar parsing completo
        return defaultColor;
    }
    
    // Colores con nombre
    if (value == "black") return 0xFF000000;
    if (value == "white") return 0xFFFFFFFF;
    if (value == "red") return 0xFFFF0000;
    if (value == "green") return 0xFF00FF00;
    if (value == "blue") return 0xFF0000FF;
    
    return defaultColor;
}

int RenderNode::GetIntProperty(const std::string& property, int defaultValue) const {
    auto it = computedStyle.find(property);
    if (it == computedStyle.end()) {
        return defaultValue;
    }
    
    std::string value = it->second;
    
    // Parse número (remover "px", "em", etc.)
    std::string numStr;
    for (char c : value) {
        if (std::isdigit(c) || c == '-' || c == '.') {
            numStr += c;
        }
    }
    
    if (numStr.empty()) {
        return defaultValue;
    }
    
    return std::stoi(numStr);
}

RenderTree::RenderTree() {}

RenderTree::~RenderTree() {
    Clear();
}

void RenderTree::Build(const std::shared_ptr<DOMNode>& domRoot, const CSSParser* cssParser) {
    Clear();
    
    if (!domRoot) {
        return;
    }
    
    m_root = BuildRenderNode(domRoot.get(), cssParser);
}

std::shared_ptr<RenderNode> RenderTree::BuildRenderNode(DOMNode* domNode, const CSSParser* cssParser) {
    if (!domNode || domNode->type == NodeType::Comment) {
        return nullptr;
    }
    
    auto renderNode = std::make_shared<RenderNode>();
    renderNode->domNode = domNode;
    
    // Computar estilos
    if (domNode->type == NodeType::Element && cssParser) {
        std::string id = domNode->GetAttribute("id");
        std::string classAttr = domNode->GetAttribute("class");
        
        std::vector<std::string> classes;
        if (!classAttr.empty()) {
            std::istringstream iss(classAttr);
            std::string className;
            while (iss >> className) {
                classes.push_back(className);
            }
        }
        
        renderNode->computedStyle = cssParser->ComputeStyle(domNode->tagName, id, classes);
    }
    
    // Check si el elemento debe ser renderizado
    if (IsDisplayNone(renderNode.get())) {
        return nullptr;
    }
    
    // Construir hijos
    for (const auto& child : domNode->children) {
        auto renderChild = BuildRenderNode(child.get(), cssParser);
        if (renderChild) {
            renderChild->parent = renderNode.get();
            renderNode->children.push_back(renderChild);
        }
    }
    
    return renderNode;
}

void RenderTree::CalculateLayout(int viewportWidth, int viewportHeight) {
    if (!m_root) {
        return;
    }
    
    m_root->layout.width = viewportWidth;
    m_root->layout.height = viewportHeight;
    m_root->layout.x = 0;
    m_root->layout.y = 0;
    
    for (auto& child : m_root->children) {
        LayoutNode(child.get(), viewportWidth);
    }
    
    // Calcular posiciones
    int cursorX = 0;
    int cursorY = 0;
    
    for (auto& child : m_root->children) {
        CalculatePosition(child.get(), cursorX, cursorY);
    }
}

void RenderTree::LayoutNode(RenderNode* node, int containingWidth) {
    if (!node) {
        return;
    }
    
    // Obtener propiedades del box model
    node->layout.marginTop = node->GetIntProperty("margin-top", 0);
    node->layout.marginRight = node->GetIntProperty("margin-right", 0);
    node->layout.marginBottom = node->GetIntProperty("margin-bottom", 0);
    node->layout.marginLeft = node->GetIntProperty("margin-left", 0);
    
    node->layout.paddingTop = node->GetIntProperty("padding-top", 0);
    node->layout.paddingRight = node->GetIntProperty("padding-right", 0);
    node->layout.paddingBottom = node->GetIntProperty("padding-bottom", 0);
    node->layout.paddingLeft = node->GetIntProperty("padding-left", 0);
    
    node->layout.borderWidth = node->GetIntProperty("border-width", 0);
    
    // Calcular ancho
    std::string widthStr = node->GetStyleProperty("width");
    if (!widthStr.empty()) {
        if (widthStr.find('%') != std::string::npos) {
            int percent = node->GetIntProperty("width", 100);
            node->layout.width = (containingWidth * percent) / 100;
        } else {
            node->layout.width = node->GetIntProperty("width", containingWidth);
        }
    } else {
        node->layout.width = containingWidth - node->layout.marginLeft - node->layout.marginRight;
    }
    
    // Calcular altura
    std::string heightStr = node->GetStyleProperty("height");
    if (!heightStr.empty()) {
        node->layout.height = node->GetIntProperty("height", 50);
    } else {
        // Auto height basado en contenido
        node->layout.height = 50; // Default
    }
    
    // Layout hijos
    for (auto& child : node->children) {
        LayoutNode(child.get(), node->layout.ContentWidth());
    }
}

void RenderTree::CalculatePosition(RenderNode* node, int& cursorX, int& cursorY) {
    if (!node) {
        return;
    }
    
    std::string display = GetDisplayType(node);
    
    if (display == "block") {
        node->layout.x = cursorX + node->layout.marginLeft;
        node->layout.y = cursorY + node->layout.marginTop;
        
        cursorY += node->layout.marginTop + node->layout.height + node->layout.marginBottom;
        
        // Layout hijos
        int childX = node->layout.x + node->layout.paddingLeft;
        int childY = node->layout.y + node->layout.paddingTop;
        
        for (auto& child : node->children) {
            CalculatePosition(child.get(), childX, childY);
        }
    } else if (display == "inline") {
        node->layout.x = cursorX + node->layout.marginLeft;
        node->layout.y = cursorY + node->layout.marginTop;
        
        cursorX += node->layout.marginLeft + node->layout.width + node->layout.marginRight;
    } else {
        // Default: block
        node->layout.x = cursorX + node->layout.marginLeft;
        node->layout.y = cursorY + node->layout.marginTop;
        
        cursorY += node->layout.marginTop + node->layout.height + node->layout.marginBottom;
    }
}

bool RenderTree::IsDisplayNone(const RenderNode* node) const {
    if (!node) {
        return true;
    }
    
    std::string display = node->GetStyleProperty("display");
    return display == "none";
}

std::string RenderTree::GetDisplayType(const RenderNode* node) const {
    if (!node) {
        return "block";
    }
    
    std::string display = node->GetStyleProperty("display");
    if (!display.empty()) {
        return display;
    }
    
    // Defaults basados en el tag
    if (node->domNode && node->domNode->type == NodeType::Element) {
        std::string tag = node->domNode->tagName;
        if (tag == "div" || tag == "p" || tag == "h1" || tag == "h2" || 
            tag == "h3" || tag == "h4" || tag == "h5" || tag == "h6") {
            return "block";
        } else if (tag == "span" || tag == "a" || tag == "strong" || tag == "em") {
            return "inline";
        }
    }
    
    return "block";
}

void RenderTree::Clear() {
    m_root.reset();
}

} // namespace DesktopFramework
