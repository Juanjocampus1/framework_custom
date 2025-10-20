#include "../include/UIBuilder.h"
#include <sstream>
#include <fstream>
#include <iostream>

namespace DesktopFramework {

// ===== DFXParser =====

DFXParser::DFXParser() {}

DFXParser::~DFXParser() {}

bool DFXParser::ParseFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return false;
    }
    
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    file.close();
    
    return ParseString(content);
}

bool DFXParser::ParseString(const std::string& dfxContent) {
    ExtractSections(dfxContent);
    return !m_html.empty();
}

void DFXParser::ExtractSections(const std::string& content) {
    m_html = ExtractSection(content, "<template>", "</template>");
    m_css = ExtractSection(content, "<style>", "</style>");
    m_script = ExtractSection(content, "<script>", "</script>");
}

std::string DFXParser::ExtractSection(const std::string& content,
                                      const std::string& startTag,
                                      const std::string& endTag) {
    size_t start = content.find(startTag);
    if (start == std::string::npos) return "";
    
    start += startTag.length();
    size_t end = content.find(endTag, start);
    if (end == std::string::npos) return "";
    
    return content.substr(start, end - start);
}

bool DFXParser::LoadIntoApp(Application* app) {
    if (!app) return false;
    
    if (!m_html.empty()) {
        app->LoadHTMLString(m_html);
    }
    
    if (!m_css.empty()) {
        app->GetRenderer()->LoadCSS(m_css);
    }
    
    // TODO: Execute script when JS engine is available
    
    return true;
}

// ===== UIBuilder =====

UIBuilder::UIBuilder() : m_elementCounter(0) {}

UIBuilder& UIBuilder::BeginContainer(const std::string& id) {
    std::string actualId = id.empty() ? GenerateId() : id;
    m_html += "<div id=\"" + actualId + "\" class=\"df-container\">";
    return *this;
}

UIBuilder& UIBuilder::EndContainer() {
    m_html += "</div>";
    return *this;
}

UIBuilder& UIBuilder::AddHeading(const std::string& text, int level) {
    m_html += "<h" + std::to_string(level) + ">" + text + "</h" + std::to_string(level) + ">";
    return *this;
}

UIBuilder& UIBuilder::AddParagraph(const std::string& text) {
    m_html += "<p>" + text + "</p>";
    return *this;
}

UIBuilder& UIBuilder::AddButton(const std::string& text, const std::string& id) {
    std::string actualId = id.empty() ? GenerateId() : id;
    m_html += "<button id=\"" + actualId + "\" class=\"df-button\">" + text + "</button>";
    return *this;
}

UIBuilder& UIBuilder::AddInput(const std::string& placeholder, const std::string& id) {
    std::string actualId = id.empty() ? GenerateId() : id;
    m_html += "<input id=\"" + actualId + "\" class=\"df-input\" placeholder=\"" + placeholder + "\" />";
    return *this;
}

UIBuilder& UIBuilder::AddImage(const std::string& src, const std::string& alt) {
    m_html += "<img src=\"" + src + "\" alt=\"" + alt + "\" />";
    return *this;
}

UIBuilder& UIBuilder::AddDivider() {
    m_html += "<hr class=\"df-divider\" />";
    m_css += ".df-divider { border: none; border-width: 1px 0 0 0; border-color: #dddddd; margin: 20px 0; }\n";
    return *this;
}

UIBuilder& UIBuilder::AddSpace(int height) {
    m_html += "<div style=\"height:" + std::to_string(height) + "px;\"></div>";
    return *this;
}

UIBuilder& UIBuilder::BeginRow() {
    m_html += "<div class=\"df-row\" style=\"display:flex; flex-direction:row; gap:10px;\">";
    return *this;
}

UIBuilder& UIBuilder::EndRow() {
    m_html += "</div>";
    return *this;
}

UIBuilder& UIBuilder::BeginColumn() {
    m_html += "<div class=\"df-column\" style=\"display:flex; flex-direction:column; gap:10px;\">";
    return *this;
}

UIBuilder& UIBuilder::EndColumn() {
    m_html += "</div>";
    return *this;
}

UIBuilder& UIBuilder::WithPadding(int padding) {
    // Aplicar al último elemento
    size_t lastDiv = m_html.rfind("<div");
    if (lastDiv != std::string::npos) {
        size_t stylePos = m_html.find("style=\"", lastDiv);
        if (stylePos != std::string::npos) {
            m_html.insert(stylePos + 7, "padding:" + std::to_string(padding) + "px;");
        }
    }
    return *this;
}

UIBuilder& UIBuilder::WithMargin(int margin) {
    size_t lastDiv = m_html.rfind("<div");
    if (lastDiv != std::string::npos) {
        size_t stylePos = m_html.find("style=\"", lastDiv);
        if (stylePos != std::string::npos) {
            m_html.insert(stylePos + 7, "margin:" + std::to_string(margin) + "px;");
        }
    }
    return *this;
}

UIBuilder& UIBuilder::WithBackground(const std::string& color) {
    size_t lastDiv = m_html.rfind("<div");
    if (lastDiv != std::string::npos) {
        size_t stylePos = m_html.find("style=\"", lastDiv);
        if (stylePos != std::string::npos) {
            m_html.insert(stylePos + 7, "background-color:" + color + ";");
        }
    }
    return *this;
}

UIBuilder& UIBuilder::WithColor(const std::string& color) {
    size_t lastDiv = m_html.rfind("<div");
    if (lastDiv != std::string::npos) {
        size_t stylePos = m_html.find("style=\"", lastDiv);
        if (stylePos != std::string::npos) {
            m_html.insert(stylePos + 7, "color:" + color + ";");
        }
    }
    return *this;
}

UIBuilder& UIBuilder::WithFontSize(int size) {
    size_t lastDiv = m_html.rfind("<div");
    if (lastDiv != std::string::npos) {
        size_t stylePos = m_html.find("style=\"", lastDiv);
        if (stylePos != std::string::npos) {
            m_html.insert(stylePos + 7, "font-size:" + std::to_string(size) + "px;");
        }
    }
    return *this;
}

std::string UIBuilder::GetHTML() {
    return "<html><body>" + m_html + "</body></html>";
}

std::string UIBuilder::GetCSS() {
    std::string baseCSS = R"(
        body {
            margin: 0;
            padding: 0;
            font-size: 16px;
        }
        .df-container {
            padding: 20px;
        }
        .df-button {
            padding: 10px 20px;
            background-color: #007bff;
            color: #ffffff;
            border: none;
            cursor: pointer;
            font-size: 16px;
            margin: 5px;
        }
        .df-input {
            padding: 10px;
            border-width: 1px;
            border-color: #cccccc;
            font-size: 16px;
            margin: 5px;
        }
    )";
    return baseCSS + m_css;
}

void UIBuilder::Reset() {
    m_html.clear();
    m_css.clear();
    m_elementCounter = 0;
}

std::string UIBuilder::GenerateId() {
    return "df_elem_" + std::to_string(++m_elementCounter);
}

// ===== ThemeBuilder =====

ThemeBuilder::Theme ThemeBuilder::DarkTheme() {
    return {
        "#007bff", // primary
        "#6c757d", // secondary
        "#212529", // background
        "#2d2d2d", // surface
        "#ffffff", // text
        "#adb5bd", // textSecondary
        "#495057", // border
        "#28a745", // success
        "#ffc107", // warning
        "#dc3545"  // error
    };
}

ThemeBuilder::Theme ThemeBuilder::LightTheme() {
    return {
        "#007bff", // primary
        "#6c757d", // secondary
        "#ffffff", // background
        "#f8f9fa", // surface
        "#212529", // text
        "#6c757d", // textSecondary
        "#dee2e6", // border
        "#28a745", // success
        "#ffc107", // warning
        "#dc3545"  // error
    };
}

ThemeBuilder::Theme ThemeBuilder::VSCodeTheme() {
    return {
        "#007acc", // primary
        "#3794ff", // secondary
        "#1e1e1e", // background
        "#252526", // surface
        "#cccccc", // text
        "#858585", // textSecondary
        "#3c3c3c", // border
        "#89d185", // success
        "#dcdcaa", // warning
        "#f48771"  // error
    };
}

ThemeBuilder::Theme ThemeBuilder::GitHubTheme() {
    return {
        "#238636", // primary
        "#1f6feb", // secondary
        "#0d1117", // background
        "#161b22", // surface
        "#c9d1d9", // text
        "#8b949e", // textSecondary
        "#30363d", // border
        "#3fb950", // success
        "#d29922", // warning
        "#f85149"  // error
    };
}

ThemeBuilder::Theme ThemeBuilder::MaterialTheme() {
    return {
        "#6200ee", // primary
        "#03dac6", // secondary
        "#121212", // background
        "#1e1e1e", // surface
        "#ffffff", // text
        "#b0b0b0", // textSecondary
        "#2c2c2c", // border
        "#00c853", // success
        "#ffd600", // warning
        "#ff5252"  // error
    };
}

std::string ThemeBuilder::GenerateCSS(const Theme& theme) {
    std::ostringstream css;
    
    css << ":root {\n";
    css << "  --primary: " << theme.primary << ";\n";
    css << "  --secondary: " << theme.secondary << ";\n";
    css << "  --background: " << theme.background << ";\n";
    css << "  --surface: " << theme.surface << ";\n";
    css << "  --text: " << theme.text << ";\n";
    css << "  --text-secondary: " << theme.textSecondary << ";\n";
    css << "  --border: " << theme.border << ";\n";
    css << "  --success: " << theme.success << ";\n";
    css << "  --warning: " << theme.warning << ";\n";
    css << "  --error: " << theme.error << ";\n";
    css << "}\n\n";
    
    css << "body {\n";
    css << "  background-color: " << theme.background << ";\n";
    css << "  color: " << theme.text << ";\n";
    css << "}\n\n";
    
    return css.str();
}

ThemeBuilder::Theme ThemeBuilder::CustomTheme(
    const std::string& primary,
    const std::string& secondary,
    const std::string& background) {
    
    return {
        primary,
        secondary,
        background,
        background,
        "#ffffff",
        "#cccccc",
        "#666666",
        "#28a745",
        "#ffc107",
        "#dc3545"
    };
}

// ===== CSSHelper =====

std::string CSSHelper::FlexRow(const std::string& justify, const std::string& align) {
    return "display:flex; flex-direction:row; justify-content:" + justify + 
           "; align-items:" + align + ";";
}

std::string CSSHelper::FlexColumn(const std::string& justify, const std::string& align) {
    return "display:flex; flex-direction:column; justify-content:" + justify + 
           "; align-items:" + align + ";";
}

std::string CSSHelper::FlexCenter() {
    return "display:flex; justify-content:center; align-items:center;";
}

std::string CSSHelper::Padding(int all) {
    return "padding:" + std::to_string(all) + "px;";
}

std::string CSSHelper::Padding(int vertical, int horizontal) {
    return "padding:" + std::to_string(vertical) + "px " + std::to_string(horizontal) + "px;";
}

std::string CSSHelper::Padding(int top, int right, int bottom, int left) {
    return "padding:" + std::to_string(top) + "px " + std::to_string(right) + "px " +
           std::to_string(bottom) + "px " + std::to_string(left) + "px;";
}

std::string CSSHelper::Margin(int all) {
    return "margin:" + std::to_string(all) + "px;";
}

std::string CSSHelper::Margin(int vertical, int horizontal) {
    return "margin:" + std::to_string(vertical) + "px " + std::to_string(horizontal) + "px;";
}

std::string CSSHelper::Size(int width, int height) {
    return "width:" + std::to_string(width) + "px; height:" + std::to_string(height) + "px;";
}

std::string CSSHelper::FullWidth() {
    return "width:100%;";
}

std::string CSSHelper::FullHeight() {
    return "height:100%;";
}

std::string CSSHelper::Background(const std::string& color) {
    return "background-color:" + color + ";";
}

std::string CSSHelper::Text(const std::string& color) {
    return "color:" + color + ";";
}

std::string CSSHelper::Border(int width, const std::string& color) {
    return "border-width:" + std::to_string(width) + "px; border-color:" + color + ";";
}

std::string CSSHelper::Font(int size, const std::string& weight) {
    return "font-size:" + std::to_string(size) + "px; font-weight:" + weight + ";";
}

std::string CSSHelper::TextAlign(const std::string& align) {
    return "text-align:" + align + ";";
}

std::string CSSHelper::Shadow(const std::string& type) {
    if (type == "small") {
        return "box-shadow: 0 1px 3px rgba(0,0,0,0.12);";
    } else if (type == "medium") {
        return "box-shadow: 0 4px 6px rgba(0,0,0,0.1);";
    } else if (type == "large") {
        return "box-shadow: 0 10px 20px rgba(0,0,0,0.15);";
    }
    return "";
}

std::string CSSHelper::Transition(const std::string& property, const std::string& duration) {
    return "transition:" + property + " " + duration + " ease;";
}

} // namespace DesktopFramework
