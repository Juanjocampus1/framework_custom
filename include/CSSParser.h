#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>

namespace DesktopFramework {

enum class SelectorType {
    Tag,        // div, p, h1, etc.
    Class,      // .className
    Id,         // #idName
    Universal   // *
};

struct CSSSelector {
    SelectorType type;
    std::string value;
    
    CSSSelector(SelectorType t, const std::string& v) : type(t), value(v) {}
};

struct CSSDeclaration {
    std::string property;
    std::string value;
    
    CSSDeclaration(const std::string& p, const std::string& v) 
        : property(p), value(v) {}
};

struct CSSRule {
    std::vector<CSSSelector> selectors;
    std::vector<CSSDeclaration> declarations;
    int specificity;
    
    CSSRule() : specificity(0) {}
};

class CSSParser {
public:
    CSSParser();
    ~CSSParser();

    // Parsear CSS
    void Parse(const std::string& css);
    
    // Obtener todas las reglas
    const std::vector<CSSRule>& GetRules() const { return m_rules; }
    
    // Encontrar reglas que coincidan con un elemento
    std::vector<const CSSRule*> FindMatchingRules(
        const std::string& tagName,
        const std::string& id,
        const std::vector<std::string>& classes
    ) const;
    
    // Calcular propiedades computadas para un elemento
    std::map<std::string, std::string> ComputeStyle(
        const std::string& tagName,
        const std::string& id,
        const std::vector<std::string>& classes
    ) const;

private:
    std::vector<CSSRule> m_rules;
    size_t m_pos;
    std::string m_css;
    
    void SkipWhitespace();
    void SkipComments();
    char CurrentChar() const;
    char NextChar();
    
    CSSRule ParseRule();
    std::vector<CSSSelector> ParseSelectors();
    CSSSelector ParseSelector();
    std::vector<CSSDeclaration> ParseDeclarations();
    CSSDeclaration ParseDeclaration();
    
    int CalculateSpecificity(const std::vector<CSSSelector>& selectors) const;
    bool SelectorMatches(const CSSSelector& selector,
                         const std::string& tagName,
                         const std::string& id,
                         const std::vector<std::string>& classes) const;
};

} // namespace DesktopFramework
