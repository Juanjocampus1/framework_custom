#pragma once

#include <string>
#include <memory>
#include "../include/Application.h"

namespace DesktopFramework {

// Formato .dfx - Desktop Framework XML
// Permite escribir HTML, CSS y C++ lógica en un solo archivo

class DFXParser {
public:
    DFXParser();
    ~DFXParser();
    
    // Parsear archivo .dfx
    bool ParseFile(const std::string& filePath);
    
    // Parsear string .dfx
    bool ParseString(const std::string& dfxContent);
    
    // Obtener las secciones parseadas
    std::string GetHTML() const { return m_html; }
    std::string GetCSS() const { return m_css; }
    std::string GetScript() const { return m_script; }
    
    // Cargar en una aplicación
    bool LoadIntoApp(Application* app);

private:
    std::string m_html;
    std::string m_css;
    std::string m_script;
    
    void ExtractSections(const std::string& content);
    std::string ExtractSection(const std::string& content, 
                               const std::string& startTag,
                               const std::string& endTag);
};

// Builder de UI - API fluida para construir interfaces
class UIBuilder {
public:
    UIBuilder();
    
    // Comenzar una sección
    UIBuilder& BeginContainer(const std::string& id = "");
    UIBuilder& EndContainer();
    
    // Añadir elementos
    UIBuilder& AddHeading(const std::string& text, int level = 1);
    UIBuilder& AddParagraph(const std::string& text);
    UIBuilder& AddButton(const std::string& text, const std::string& id = "");
    UIBuilder& AddInput(const std::string& placeholder = "", const std::string& id = "");
    UIBuilder& AddImage(const std::string& src, const std::string& alt = "");
    UIBuilder& AddDivider();
    UIBuilder& AddSpace(int height = 20);
    
    // Layouts
    UIBuilder& BeginRow();
    UIBuilder& EndRow();
    UIBuilder& BeginColumn();
    UIBuilder& EndColumn();
    
    // Estilos rápidos
    UIBuilder& WithPadding(int padding);
    UIBuilder& WithMargin(int margin);
    UIBuilder& WithBackground(const std::string& color);
    UIBuilder& WithColor(const std::string& color);
    UIBuilder& WithFontSize(int size);
    
    // Obtener resultado
    std::string GetHTML();
    std::string GetCSS();
    
    // Resetear
    void Reset();

private:
    std::string m_html;
    std::string m_css;
    int m_elementCounter;
    
    std::string GenerateId();
};

// Helper para crear temas completos
class ThemeBuilder {
public:
    struct Theme {
        std::string primary;
        std::string secondary;
        std::string background;
        std::string surface;
        std::string text;
        std::string textSecondary;
        std::string border;
        std::string success;
        std::string warning;
        std::string error;
    };
    
    // Temas predefinidos
    static Theme DarkTheme();
    static Theme LightTheme();
    static Theme VSCodeTheme();
    static Theme GitHubTheme();
    static Theme MaterialTheme();
    
    // Generar CSS desde tema
    static std::string GenerateCSS(const Theme& theme);
    
    // Crear tema personalizado
    static Theme CustomTheme(
        const std::string& primary,
        const std::string& secondary,
        const std::string& background
    );
};

// Helper para CSS común
class CSSHelper {
public:
    // Flex helpers
    static std::string FlexRow(const std::string& justify = "start", 
                               const std::string& align = "start");
    static std::string FlexColumn(const std::string& justify = "start", 
                                  const std::string& align = "start");
    static std::string FlexCenter();
    
    // Spacing
    static std::string Padding(int all);
    static std::string Padding(int vertical, int horizontal);
    static std::string Padding(int top, int right, int bottom, int left);
    static std::string Margin(int all);
    static std::string Margin(int vertical, int horizontal);
    
    // Sizing
    static std::string Size(int width, int height);
    static std::string FullWidth();
    static std::string FullHeight();
    
    // Colors
    static std::string Background(const std::string& color);
    static std::string Text(const std::string& color);
    static std::string Border(int width, const std::string& color);
    
    // Typography
    static std::string Font(int size, const std::string& weight = "normal");
    static std::string TextAlign(const std::string& align);
    
    // Shadows
    static std::string Shadow(const std::string& type = "medium");
    
    // Transitions
    static std::string Transition(const std::string& property = "all", 
                                  const std::string& duration = "0.3s");
};

} // namespace DesktopFramework
