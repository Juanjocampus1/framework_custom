#include "../include/CSSParser.h"
#include <cctype>
#include <algorithm>
#include <iostream>

namespace DesktopFramework {

CSSParser::CSSParser() : m_pos(0) {}

CSSParser::~CSSParser() {}

void CSSParser::Parse(const std::string& css) {
    m_css = css;
    m_pos = 0;
    m_rules.clear();
    
    while (m_pos < m_css.length()) {
        SkipWhitespace();
        SkipComments();
        
        if (m_pos >= m_css.length()) {
            break;
        }
        
        CSSRule rule = ParseRule();
        if (!rule.selectors.empty()) {
            rule.specificity = CalculateSpecificity(rule.selectors);
            m_rules.push_back(rule);
        }
    }
}

void CSSParser::SkipWhitespace() {
    while (m_pos < m_css.length() && std::isspace(m_css[m_pos])) {
        m_pos++;
    }
}

void CSSParser::SkipComments() {
    while (m_pos < m_css.length() - 1) {
        if (m_css[m_pos] == '/' && m_css[m_pos + 1] == '*') {
            m_pos += 2;
            while (m_pos < m_css.length() - 1) {
                if (m_css[m_pos] == '*' && m_css[m_pos + 1] == '/') {
                    m_pos += 2;
                    break;
                }
                m_pos++;
            }
            SkipWhitespace();
        } else {
            break;
        }
    }
}

char CSSParser::CurrentChar() const {
    return (m_pos < m_css.length()) ? m_css[m_pos] : '\0';
}

char CSSParser::NextChar() {
    if (m_pos < m_css.length()) {
        m_pos++;
    }
    return CurrentChar();
}

CSSRule CSSParser::ParseRule() {
    CSSRule rule;
    
    rule.selectors = ParseSelectors();
    
    SkipWhitespace();
    
    if (CurrentChar() == '{') {
        m_pos++;
        rule.declarations = ParseDeclarations();
        
        if (CurrentChar() == '}') {
            m_pos++;
        }
    }
    
    return rule;
}

std::vector<CSSSelector> CSSParser::ParseSelectors() {
    std::vector<CSSSelector> selectors;
    
    while (m_pos < m_css.length() && CurrentChar() != '{') {
        SkipWhitespace();
        
        CSSSelector selector = ParseSelector();
        if (!selector.value.empty()) {
            selectors.push_back(selector);
        }
        
        SkipWhitespace();
        
        if (CurrentChar() == ',') {
            m_pos++;
        }
    }
    
    return selectors;
}

CSSSelector CSSParser::ParseSelector() {
    SkipWhitespace();
    
    if (CurrentChar() == '#') {
        // ID selector
        m_pos++;
        std::string id;
        while (m_pos < m_css.length() && (std::isalnum(CurrentChar()) || 
               CurrentChar() == '_' || CurrentChar() == '-')) {
            id += CurrentChar();
            m_pos++;
        }
        return CSSSelector(SelectorType::Id, id);
    } else if (CurrentChar() == '.') {
        // Class selector
        m_pos++;
        std::string className;
        while (m_pos < m_css.length() && (std::isalnum(CurrentChar()) || 
               CurrentChar() == '_' || CurrentChar() == '-')) {
            className += CurrentChar();
            m_pos++;
        }
        return CSSSelector(SelectorType::Class, className);
    } else if (CurrentChar() == '*') {
        // Universal selector
        m_pos++;
        return CSSSelector(SelectorType::Universal, "*");
    } else {
        // Tag selector
        std::string tagName;
        while (m_pos < m_css.length() && (std::isalnum(CurrentChar()) || 
               CurrentChar() == '_' || CurrentChar() == '-')) {
            tagName += CurrentChar();
            m_pos++;
        }
        return CSSSelector(SelectorType::Tag, tagName);
    }
}

std::vector<CSSDeclaration> CSSParser::ParseDeclarations() {
    std::vector<CSSDeclaration> declarations;
    
    while (m_pos < m_css.length() && CurrentChar() != '}') {
        SkipWhitespace();
        
        if (CurrentChar() == '}') {
            break;
        }
        
        CSSDeclaration decl = ParseDeclaration();
        if (!decl.property.empty()) {
            declarations.push_back(decl);
        }
        
        SkipWhitespace();
        
        if (CurrentChar() == ';') {
            m_pos++;
        }
    }
    
    return declarations;
}

CSSDeclaration CSSParser::ParseDeclaration() {
    SkipWhitespace();
    
    // Parsear propiedad
    std::string property;
    while (m_pos < m_css.length() && CurrentChar() != ':' && CurrentChar() != '}') {
        if (!std::isspace(CurrentChar())) {
            property += CurrentChar();
        }
        m_pos++;
    }
    
    if (CurrentChar() != ':') {
        return CSSDeclaration("", "");
    }
    
    m_pos++; // consumir ':'
    SkipWhitespace();
    
    // Parsear valor
    std::string value;
    while (m_pos < m_css.length() && CurrentChar() != ';' && CurrentChar() != '}') {
        value += CurrentChar();
        m_pos++;
    }
    
    // Trim whitespace del valor
    size_t start = 0;
    while (start < value.length() && std::isspace(value[start])) {
        start++;
    }
    size_t end = value.length();
    while (end > start && std::isspace(value[end - 1])) {
        end--;
    }
    value = value.substr(start, end - start);
    
    return CSSDeclaration(property, value);
}

int CSSParser::CalculateSpecificity(const std::vector<CSSSelector>& selectors) const {
    int specificity = 0;
    
    for (const auto& selector : selectors) {
        switch (selector.type) {
            case SelectorType::Id:
                specificity += 100;
                break;
            case SelectorType::Class:
                specificity += 10;
                break;
            case SelectorType::Tag:
                specificity += 1;
                break;
            case SelectorType::Universal:
                specificity += 0;
                break;
        }
    }
    
    return specificity;
}

std::vector<const CSSRule*> CSSParser::FindMatchingRules(
    const std::string& tagName,
    const std::string& id,
    const std::vector<std::string>& classes) const {
    
    std::vector<const CSSRule*> matchingRules;
    
    for (const auto& rule : m_rules) {
        bool matches = false;
        
        for (const auto& selector : rule.selectors) {
            if (SelectorMatches(selector, tagName, id, classes)) {
                matches = true;
                break;
            }
        }
        
        if (matches) {
            matchingRules.push_back(&rule);
        }
    }
    
    // Ordenar por especificidad
    std::sort(matchingRules.begin(), matchingRules.end(),
              [](const CSSRule* a, const CSSRule* b) {
                  return a->specificity < b->specificity;
              });
    
    return matchingRules;
}

bool CSSParser::SelectorMatches(const CSSSelector& selector,
                                const std::string& tagName,
                                const std::string& id,
                                const std::vector<std::string>& classes) const {
    switch (selector.type) {
        case SelectorType::Tag:
            return selector.value == tagName;
        case SelectorType::Id:
            return selector.value == id;
        case SelectorType::Class:
            return std::find(classes.begin(), classes.end(), selector.value) != classes.end();
        case SelectorType::Universal:
            return true;
    }
    return false;
}

std::map<std::string, std::string> CSSParser::ComputeStyle(
    const std::string& tagName,
    const std::string& id,
    const std::vector<std::string>& classes) const {
    
    std::map<std::string, std::string> style;
    
    auto matchingRules = FindMatchingRules(tagName, id, classes);
    
    // Aplicar declaraciones en orden de especificidad
    for (const auto* rule : matchingRules) {
        for (const auto& decl : rule->declarations) {
            style[decl.property] = decl.value;
        }
    }
    
    return style;
}

} // namespace DesktopFramework
