#include "../include/Components.h"
#include <sstream>

namespace DesktopFramework {
namespace Components {

// ===== Button =====

Button::Button(const std::string& text, Style style)
    : m_text(text), m_style(style), m_size("medium") {}

Button& Button::OnClick(std::function<void()> callback) {
    m_onClick = callback;
    return *this;
}

Button& Button::SetId(const std::string& id) {
    m_id = id;
    return *this;
}

Button& Button::SetClass(const std::string& className) {
    m_className = className;
    return *this;
}

Button& Button::SetSize(const std::string& size) {
    m_size = size;
    return *this;
}

std::string Button::Render() {
    std::ostringstream html;
    html << "<button";
    
    if (!m_id.empty()) html << " id=\"" << m_id << "\"";
    
    std::string classes = "df-button df-button-";
    switch (m_style) {
        case Style::Primary: classes += "primary"; break;
        case Style::Secondary: classes += "secondary"; break;
        case Style::Success: classes += "success"; break;
        case Style::Danger: classes += "danger"; break;
        case Style::Warning: classes += "warning"; break;
    }
    classes += " df-button-" + m_size;
    if (!m_className.empty()) classes += " " + m_className;
    
    html << " class=\"" << classes << "\"";
    html << ">" << m_text << "</button>";
    
    return html.str();
}

std::string Button::GetStyles() {
    return R"(
        .df-button {
            border: none;
            border-width: 0;
            padding: 10px 20px;
            font-size: 16px;
            cursor: pointer;
            border-width: 1px;
            margin: 5px;
        }
        .df-button-small { padding: 5px 10px; font-size: 14px; }
        .df-button-medium { padding: 10px 20px; font-size: 16px; }
        .df-button-large { padding: 15px 30px; font-size: 18px; }
        .df-button-primary { background-color: #007bff; color: #ffffff; }
        .df-button-secondary { background-color: #6c757d; color: #ffffff; }
        .df-button-success { background-color: #28a745; color: #ffffff; }
        .df-button-danger { background-color: #dc3545; color: #ffffff; }
        .df-button-warning { background-color: #ffc107; color: #212529; }
    )";
}

// ===== Input =====

Input::Input(const std::string& placeholder, Type type)
    : m_placeholder(placeholder), m_type(type), m_required(false) {}

Input& Input::SetId(const std::string& id) {
    m_id = id;
    return *this;
}

Input& Input::SetValue(const std::string& value) {
    m_value = value;
    return *this;
}

Input& Input::SetPlaceholder(const std::string& placeholder) {
    m_placeholder = placeholder;
    return *this;
}

Input& Input::SetRequired(bool required) {
    m_required = required;
    return *this;
}

std::string Input::Render() {
    std::ostringstream html;
    html << "<input";
    
    if (!m_id.empty()) html << " id=\"" << m_id << "\"";
    
    html << " class=\"df-input\"";
    
    switch (m_type) {
        case Type::Text: html << " type=\"text\""; break;
        case Type::Password: html << " type=\"password\""; break;
        case Type::Email: html << " type=\"email\""; break;
        case Type::Number: html << " type=\"number\""; break;
    }
    
    if (!m_placeholder.empty()) html << " placeholder=\"" << m_placeholder << "\"";
    if (!m_value.empty()) html << " value=\"" << m_value << "\"";
    if (m_required) html << " required";
    
    html << " />";
    
    return html.str();
}

std::string Input::GetStyles() {
    return R"(
        .df-input {
            padding: 10px;
            border-width: 1px;
            border-color: #cccccc;
            font-size: 16px;
            width: 200px;
            margin: 5px;
        }
    )";
}

// ===== Card =====

Card::Card(const std::string& title, const std::string& content)
    : m_title(title), m_content(content) {}

Card& Card::SetTitle(const std::string& title) {
    m_title = title;
    return *this;
}

Card& Card::SetContent(const std::string& content) {
    m_content = content;
    return *this;
}

Card& Card::SetFooter(const std::string& footer) {
    m_footer = footer;
    return *this;
}

Card& Card::SetImage(const std::string& imageUrl) {
    m_imageUrl = imageUrl;
    return *this;
}

Card& Card::SetId(const std::string& id) {
    m_id = id;
    return *this;
}

std::string Card::Render() {
    std::ostringstream html;
    html << "<div";
    if (!m_id.empty()) html << " id=\"" << m_id << "\"";
    html << " class=\"df-card\">";
    
    if (!m_imageUrl.empty()) {
        html << "<img class=\"df-card-image\" src=\"" << m_imageUrl << "\" />";
    }
    
    html << "<div class=\"df-card-body\">";
    
    if (!m_title.empty()) {
        html << "<h3 class=\"df-card-title\">" << m_title << "</h3>";
    }
    
    if (!m_content.empty()) {
        html << "<p class=\"df-card-content\">" << m_content << "</p>";
    }
    
    html << "</div>"; // body
    
    if (!m_footer.empty()) {
        html << "<div class=\"df-card-footer\">" << m_footer << "</div>";
    }
    
    html << "</div>"; // card
    
    return html.str();
}

std::string Card::GetStyles() {
    return R"(
        .df-card {
            background-color: #ffffff;
            border-width: 1px;
            border-color: #dddddd;
            margin: 10px;
            padding: 0;
        }
        .df-card-image {
            width: 100%;
            height: 200px;
        }
        .df-card-body {
            padding: 20px;
        }
        .df-card-title {
            font-size: 24px;
            margin: 0 0 10px 0;
            color: #333333;
        }
        .df-card-content {
            font-size: 16px;
            color: #666666;
            margin: 0;
        }
        .df-card-footer {
            padding: 15px 20px;
            background-color: #f8f9fa;
            border-width: 1px 0 0 0;
            border-color: #dddddd;
        }
    )";
}

// ===== Container =====

Container::Container(Layout layout)
    : m_layout(layout), m_direction(Direction::Row), 
      m_justify(Justify::Start), m_align(Align::Start),
      m_gap(10), m_padding(0) {}

Container& Container::SetDirection(Direction dir) {
    m_direction = dir;
    return *this;
}

Container& Container::SetJustify(Justify justify) {
    m_justify = justify;
    return *this;
}

Container& Container::SetAlign(Align align) {
    m_align = align;
    return *this;
}

Container& Container::SetGap(int gap) {
    m_gap = gap;
    return *this;
}

Container& Container::SetPadding(int padding) {
    m_padding = padding;
    return *this;
}

Container& Container::AddChild(const std::string& childHtml) {
    m_children.push_back(childHtml);
    return *this;
}

Container& Container::SetId(const std::string& id) {
    m_id = id;
    return *this;
}

std::string Container::Render() {
    std::ostringstream html;
    html << "<div";
    if (!m_id.empty()) html << " id=\"" << m_id << "\"";
    html << " class=\"df-container df-container-";
    
    switch (m_layout) {
        case Layout::Flex: html << "flex"; break;
        case Layout::Grid: html << "grid"; break;
        case Layout::Block: html << "block"; break;
    }
    
    html << "\" style=\"";
    html << "padding:" << m_padding << "px;";
    
    if (m_layout == Layout::Flex) {
        html << "display:flex;";
        html << "flex-direction:" << (m_direction == Direction::Row ? "row" : "column") << ";";
        html << "gap:" << m_gap << "px;";
    }
    
    html << "\">";
    
    for (const auto& child : m_children) {
        html << child;
    }
    
    html << "</div>";
    
    return html.str();
}

std::string Container::GetStyles() {
    return R"(
        .df-container {
            width: 100%;
        }
        .df-container-flex {
            display: flex;
        }
        .df-container-grid {
            display: grid;
        }
        .df-container-block {
            display: block;
        }
    )";
}

// ===== Navbar =====

Navbar::Navbar(const std::string& brand)
    : m_brand(brand), m_theme("dark") {}

Navbar& Navbar::SetBrand(const std::string& brand) {
    m_brand = brand;
    return *this;
}

Navbar& Navbar::AddItem(const std::string& label, const std::string& href, bool active) {
    m_items.push_back({label, href, active});
    return *this;
}

Navbar& Navbar::SetTheme(const std::string& theme) {
    m_theme = theme;
    return *this;
}

std::string Navbar::Render() {
    std::ostringstream html;
    html << "<nav class=\"df-navbar df-navbar-" << m_theme << "\">";
    
    if (!m_brand.empty()) {
        html << "<div class=\"df-navbar-brand\">" << m_brand << "</div>";
    }
    
    html << "<div class=\"df-navbar-items\">";
    for (const auto& item : m_items) {
        html << "<a href=\"" << item.href << "\" class=\"df-navbar-item";
        if (item.active) html << " df-navbar-item-active";
        html << "\">" << item.label << "</a>";
    }
    html << "</div>";
    
    html << "</nav>";
    
    return html.str();
}

std::string Navbar::GetStyles() {
    return R"(
        .df-navbar {
            padding: 15px 30px;
            display: flex;
        }
        .df-navbar-dark {
            background-color: #212529;
            color: #ffffff;
        }
        .df-navbar-light {
            background-color: #f8f9fa;
            color: #212529;
        }
        .df-navbar-brand {
            font-size: 24px;
            margin-right: 30px;
        }
        .df-navbar-items {
            display: flex;
        }
        .df-navbar-item {
            padding: 8px 15px;
            margin: 0 5px;
            color: inherit;
        }
        .df-navbar-item-active {
            background-color: rgba(255,255,255,0.1);
        }
    )";
}

// ===== Alert =====

Alert::Alert(const std::string& message, Type type)
    : m_message(message), m_type(type), m_dismissible(false) {}

Alert& Alert::SetDismissible(bool dismissible) {
    m_dismissible = dismissible;
    return *this;
}

Alert& Alert::SetId(const std::string& id) {
    m_id = id;
    return *this;
}

std::string Alert::Render() {
    std::ostringstream html;
    html << "<div";
    if (!m_id.empty()) html << " id=\"" << m_id << "\"";
    html << " class=\"df-alert df-alert-";
    
    switch (m_type) {
        case Type::Info: html << "info"; break;
        case Type::Success: html << "success"; break;
        case Type::Warning: html << "warning"; break;
        case Type::Error: html << "error"; break;
    }
    
    html << "\">";
    html << m_message;
    
    if (m_dismissible) {
        html << "<span class=\"df-alert-close\">×</span>";
    }
    
    html << "</div>";
    
    return html.str();
}

std::string Alert::GetStyles() {
    return R"(
        .df-alert {
            padding: 15px 20px;
            margin: 10px;
            border-width: 1px;
        }
        .df-alert-info {
            background-color: #d1ecf1;
            color: #0c5460;
            border-color: #bee5eb;
        }
        .df-alert-success {
            background-color: #d4edda;
            color: #155724;
            border-color: #c3e6cb;
        }
        .df-alert-warning {
            background-color: #fff3cd;
            color: #856404;
            border-color: #ffeeba;
        }
        .df-alert-error {
            background-color: #f8d7da;
            color: #721c24;
            border-color: #f5c6cb;
        }
        .df-alert-close {
            float: right;
            font-size: 24px;
            cursor: pointer;
        }
    )";
}

} // namespace Components
} // namespace DesktopFramework
