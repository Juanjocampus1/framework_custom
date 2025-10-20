#include "../include/HTMLParser.h"
#include <cctype>
#include <algorithm>

namespace DesktopFramework {

HTMLParser::HTMLParser() : m_pos(0) {}

HTMLParser::~HTMLParser() {}

std::shared_ptr<DOMNode> HTMLParser::Parse(const std::string& html) {
    m_html = html;
    m_pos = 0;
    
    m_root = std::make_shared<DOMNode>();
    m_root->type = NodeType::Element;
    m_root->tagName = "root";
    
    while (m_pos < m_html.length()) {
        auto node = ParseNode();
        if (node) {
            node->parent = m_root.get();
            m_root->children.push_back(node);
        }
    }
    
    return m_root;
}

void HTMLParser::SkipWhitespace() {
    while (m_pos < m_html.length() && std::isspace(m_html[m_pos])) {
        m_pos++;
    }
}

char HTMLParser::CurrentChar() const {
    return (m_pos < m_html.length()) ? m_html[m_pos] : '\0';
}

char HTMLParser::NextChar() {
    if (m_pos < m_html.length()) {
        m_pos++;
    }
    return CurrentChar();
}

bool HTMLParser::Match(const std::string& str) {
    if (m_pos + str.length() > m_html.length()) {
        return false;
    }
    return m_html.substr(m_pos, str.length()) == str;
}

std::shared_ptr<DOMNode> HTMLParser::ParseNode() {
    SkipWhitespace();
    
    if (CurrentChar() == '<') {
        if (Match("<!--")) {
            // Comentario
            m_pos += 4;
            while (!Match("-->") && m_pos < m_html.length()) {
                m_pos++;
            }
            if (Match("-->")) {
                m_pos += 3;
            }
            return nullptr;
        } else {
            return ParseElement();
        }
    } else {
        return ParseText();
    }
}

std::shared_ptr<DOMNode> HTMLParser::ParseElement() {
    auto node = std::make_shared<DOMNode>();
    node->type = NodeType::Element;
    
    // Consumir '<'
    m_pos++;
    
    // Leer nombre del tag
    std::string tagName;
    while (m_pos < m_html.length() && !std::isspace(CurrentChar()) && 
           CurrentChar() != '>' && CurrentChar() != '/') {
        tagName += CurrentChar();
        m_pos++;
    }
    
    node->tagName = tagName;
    
    // Parsear atributos
    node->attributes = ParseAttributes();
    
    SkipWhitespace();
    
    // Self-closing tag?
    if (CurrentChar() == '/') {
        m_pos++; // consumir '/'
        if (CurrentChar() == '>') {
            m_pos++; // consumir '>'
        }
        return node;
    }
    
    // Consumir '>'
    if (CurrentChar() == '>') {
        m_pos++;
    }
    
    // Tags void (no tienen contenido)
    std::vector<std::string> voidTags = {"img", "br", "hr", "input", "meta", "link"};
    if (std::find(voidTags.begin(), voidTags.end(), tagName) != voidTags.end()) {
        return node;
    }
    
    // Parsear hijos
    while (m_pos < m_html.length()) {
        SkipWhitespace();
        
        // Closing tag?
        if (Match("</" + tagName)) {
            m_pos += 2 + tagName.length();
            while (CurrentChar() != '>' && m_pos < m_html.length()) {
                m_pos++;
            }
            if (CurrentChar() == '>') {
                m_pos++;
            }
            break;
        }
        
        auto child = ParseNode();
        if (child) {
            child->parent = node.get();
            node->children.push_back(child);
        }
    }
    
    return node;
}

std::shared_ptr<DOMNode> HTMLParser::ParseText() {
    auto node = std::make_shared<DOMNode>();
    node->type = NodeType::Text;
    
    std::string text;
    while (m_pos < m_html.length() && CurrentChar() != '<') {
        text += CurrentChar();
        m_pos++;
    }
    
    // Trim whitespace
    size_t start = 0;
    while (start < text.length() && std::isspace(text[start])) {
        start++;
    }
    size_t end = text.length();
    while (end > start && std::isspace(text[end - 1])) {
        end--;
    }
    
    text = text.substr(start, end - start);
    
    if (text.empty()) {
        return nullptr;
    }
    
    node->textContent = text;
    return node;
}

std::map<std::string, std::string> HTMLParser::ParseAttributes() {
    std::map<std::string, std::string> attributes;
    
    while (m_pos < m_html.length()) {
        SkipWhitespace();
        
        if (CurrentChar() == '>' || CurrentChar() == '/') {
            break;
        }
        
        // Leer nombre del atributo
        std::string name;
        while (m_pos < m_html.length() && !std::isspace(CurrentChar()) && 
               CurrentChar() != '=' && CurrentChar() != '>' && CurrentChar() != '/') {
            name += CurrentChar();
            m_pos++;
        }
        
        if (name.empty()) {
            break;
        }
        
        SkipWhitespace();
        
        std::string value;
        if (CurrentChar() == '=') {
            m_pos++; // consumir '='
            SkipWhitespace();
            
            // Valor entre comillas
            if (CurrentChar() == '"' || CurrentChar() == '\'') {
                char quote = CurrentChar();
                m_pos++; // consumir comilla inicial
                
                while (m_pos < m_html.length() && CurrentChar() != quote) {
                    value += CurrentChar();
                    m_pos++;
                }
                
                if (CurrentChar() == quote) {
                    m_pos++; // consumir comilla final
                }
            } else {
                // Valor sin comillas
                while (m_pos < m_html.length() && !std::isspace(CurrentChar()) && 
                       CurrentChar() != '>') {
                    value += CurrentChar();
                    m_pos++;
                }
            }
        }
        
        attributes[name] = value;
    }
    
    return attributes;
}

std::vector<DOMNode*> HTMLParser::GetElementsByTagName(const std::string& tagName) {
    std::vector<DOMNode*> result;
    if (m_root) {
        CollectElementsByTagName(m_root.get(), tagName, result);
    }
    return result;
}

void HTMLParser::CollectElementsByTagName(DOMNode* node, const std::string& tagName, 
                                         std::vector<DOMNode*>& result) {
    if (node->type == NodeType::Element && node->tagName == tagName) {
        result.push_back(node);
    }
    
    for (auto& child : node->children) {
        CollectElementsByTagName(child.get(), tagName, result);
    }
}

DOMNode* HTMLParser::GetElementById(const std::string& id) {
    if (m_root) {
        return FindElementById(m_root.get(), id);
    }
    return nullptr;
}

DOMNode* HTMLParser::FindElementById(DOMNode* node, const std::string& id) {
    if (node->type == NodeType::Element && node->GetAttribute("id") == id) {
        return node;
    }
    
    for (auto& child : node->children) {
        DOMNode* result = FindElementById(child.get(), id);
        if (result) {
            return result;
        }
    }
    
    return nullptr;
}

std::vector<DOMNode*> HTMLParser::GetElementsByClassName(const std::string& className) {
    std::vector<DOMNode*> result;
    if (m_root) {
        CollectElementsByClassName(m_root.get(), className, result);
    }
    return result;
}

void HTMLParser::CollectElementsByClassName(DOMNode* node, const std::string& className,
                                           std::vector<DOMNode*>& result) {
    if (node->type == NodeType::Element) {
        std::string classAttr = node->GetAttribute("class");
        if (classAttr.find(className) != std::string::npos) {
            result.push_back(node);
        }
    }
    
    for (auto& child : node->children) {
        CollectElementsByClassName(child.get(), className, result);
    }
}

} // namespace DesktopFramework
