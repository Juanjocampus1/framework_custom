#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>

namespace DesktopFramework {

enum class NodeType {
    Element,
    Text,
    Comment
};

struct DOMNode {
    NodeType type;
    std::string tagName;
    std::string textContent;
    std::map<std::string, std::string> attributes;
    std::vector<std::shared_ptr<DOMNode>> children;
    DOMNode* parent;
    
    DOMNode() : type(NodeType::Element), parent(nullptr) {}
    
    std::string GetAttribute(const std::string& name) const {
        auto it = attributes.find(name);
        return (it != attributes.end()) ? it->second : "";
    }
    
    bool HasAttribute(const std::string& name) const {
        return attributes.find(name) != attributes.end();
    }
};

class HTMLParser {
public:
    HTMLParser();
    ~HTMLParser();

    // Parsear HTML y crear el DOM tree
    std::shared_ptr<DOMNode> Parse(const std::string& html);
    
    // Obtener el DOM root
    std::shared_ptr<DOMNode> GetRoot() const { return m_root; }
    
    // Buscar elementos por tag
    std::vector<DOMNode*> GetElementsByTagName(const std::string& tagName);
    
    // Buscar elemento por ID
    DOMNode* GetElementById(const std::string& id);
    
    // Buscar elementos por clase
    std::vector<DOMNode*> GetElementsByClassName(const std::string& className);

private:
    std::shared_ptr<DOMNode> m_root;
    size_t m_pos;
    std::string m_html;
    
    void SkipWhitespace();
    char CurrentChar() const;
    char NextChar();
    bool Match(const std::string& str);
    
    std::shared_ptr<DOMNode> ParseNode();
    std::shared_ptr<DOMNode> ParseElement();
    std::shared_ptr<DOMNode> ParseText();
    std::map<std::string, std::string> ParseAttributes();
    
    void CollectElementsByTagName(DOMNode* node, const std::string& tagName, std::vector<DOMNode*>& result);
    void CollectElementsByClassName(DOMNode* node, const std::string& className, std::vector<DOMNode*>& result);
    DOMNode* FindElementById(DOMNode* node, const std::string& id);
};

} // namespace DesktopFramework
