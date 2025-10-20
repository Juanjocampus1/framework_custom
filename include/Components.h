#pragma once

#include <string>
#include <map>
#include <vector>
#include <functional>

namespace DesktopFramework {
namespace Components {

// Estructura para propiedades de componentes
struct ComponentProps {
    std::map<std::string, std::string> attributes;
    std::string text;
    std::string className;
    std::string id;
    
    ComponentProps& SetText(const std::string& t) { text = t; return *this; }
    ComponentProps& SetClass(const std::string& c) { className = c; return *this; }
    ComponentProps& SetId(const std::string& i) { id = i; return *this; }
    ComponentProps& SetAttr(const std::string& key, const std::string& val) {
        attributes[key] = val;
        return *this;
    }
};

// Clase base para componentes
class Component {
public:
    virtual ~Component() = default;
    virtual std::string Render() = 0;
    virtual std::string GetStyles() { return ""; }
};

// Botón
class Button : public Component {
public:
    enum class Style { Primary, Secondary, Success, Danger, Warning };
    
    Button(const std::string& text, Style style = Style::Primary);
    
    Button& OnClick(std::function<void()> callback);
    Button& SetId(const std::string& id);
    Button& SetClass(const std::string& className);
    Button& SetSize(const std::string& size); // small, medium, large
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_text;
    std::string m_id;
    std::string m_className;
    std::string m_size;
    Style m_style;
    std::function<void()> m_onClick;
};

// Input
class Input : public Component {
public:
    enum class Type { Text, Password, Email, Number };
    
    Input(const std::string& placeholder = "", Type type = Type::Text);
    
    Input& SetId(const std::string& id);
    Input& SetValue(const std::string& value);
    Input& SetPlaceholder(const std::string& placeholder);
    Input& SetRequired(bool required);
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_id;
    std::string m_placeholder;
    std::string m_value;
    Type m_type;
    bool m_required;
};

// Card
class Card : public Component {
public:
    Card(const std::string& title = "", const std::string& content = "");
    
    Card& SetTitle(const std::string& title);
    Card& SetContent(const std::string& content);
    Card& SetFooter(const std::string& footer);
    Card& SetImage(const std::string& imageUrl);
    Card& SetId(const std::string& id);
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_id;
    std::string m_title;
    std::string m_content;
    std::string m_footer;
    std::string m_imageUrl;
};

// Container (Flex/Grid)
class Container : public Component {
public:
    enum class Layout { Flex, Grid, Block };
    enum class Direction { Row, Column };
    enum class Justify { Start, Center, End, SpaceBetween, SpaceAround };
    enum class Align { Start, Center, End, Stretch };
    
    Container(Layout layout = Layout::Flex);
    
    Container& SetDirection(Direction dir);
    Container& SetJustify(Justify justify);
    Container& SetAlign(Align align);
    Container& SetGap(int gap);
    Container& SetPadding(int padding);
    Container& AddChild(const std::string& childHtml);
    Container& SetId(const std::string& id);
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_id;
    Layout m_layout;
    Direction m_direction;
    Justify m_justify;
    Align m_align;
    int m_gap;
    int m_padding;
    std::vector<std::string> m_children;
};

// Navbar
class Navbar : public Component {
public:
    struct NavItem {
        std::string label;
        std::string href;
        bool active;
    };
    
    Navbar(const std::string& brand = "");
    
    Navbar& SetBrand(const std::string& brand);
    Navbar& AddItem(const std::string& label, const std::string& href = "#", bool active = false);
    Navbar& SetTheme(const std::string& theme); // light, dark
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_brand;
    std::string m_theme;
    std::vector<NavItem> m_items;
};

// Modal
class Modal : public Component {
public:
    Modal(const std::string& title, const std::string& content);
    
    Modal& SetId(const std::string& id);
    Modal& SetSize(const std::string& size); // small, medium, large
    Modal& AddButton(const std::string& text, const std::string& action);
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_id;
    std::string m_title;
    std::string m_content;
    std::string m_size;
    std::vector<std::pair<std::string, std::string>> m_buttons;
};

// Alert
class Alert : public Component {
public:
    enum class Type { Info, Success, Warning, Error };
    
    Alert(const std::string& message, Type type = Type::Info);
    
    Alert& SetDismissible(bool dismissible);
    Alert& SetId(const std::string& id);
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_id;
    std::string m_message;
    Type m_type;
    bool m_dismissible;
};

// Form
class Form : public Component {
public:
    Form(const std::string& action = "");
    
    Form& AddField(const std::string& label, const std::string& inputHtml);
    Form& AddSubmitButton(const std::string& text = "Submit");
    Form& SetId(const std::string& id);
    
    std::string Render() override;
    std::string GetStyles() override;

private:
    std::string m_id;
    std::string m_action;
    std::vector<std::pair<std::string, std::string>> m_fields;
    std::string m_submitText;
};

} // namespace Components
} // namespace DesktopFramework
