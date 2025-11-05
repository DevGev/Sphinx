#include "node.hpp"

using namespace Layout;

StylizedNode::StylizedNode(DOM::Node* node, CSS::Stylesheet* stylesheet, XC::xwindow* window)
{
    m_node = node;
    m_stylesheet = stylesheet;
    m_window = window;
    match_style_rules();
    compute_style();

    for (const auto& child : node->children()) {
        auto stylized_node = new StylizedNode(child, stylesheet, window);
        add_child(stylized_node);
    }
}

StylizedNode::~StylizedNode()
{
    remove_children();
}

void StylizedNode::reset_style_rules()
{
    m_style_rules.clear();
}

void StylizedNode::add_child(StylizedNode* child)
{
    m_children.push_back(child);
}

void StylizedNode::remove_children()
{
    for (auto& child : m_children)
        delete child;
    m_children.clear();
}

size_value_t StylizedNode::create_size_value(const std::string& value)
{
    size_value_t size;
    if (value.empty())
        return size;

    std::string number_value;
    std::string unit;

    for (const auto& c : value) {
        if (std::isdigit(c))
            number_value += c;
        else
            unit += c;
    }

    /* TODO: more units & float */
    if (unit == "px") {
        size.unit = PIXEL_SIZE;
        size.value = std::stoi(number_value);
    }
    else if (unit == "%") {
        size.unit = PERCENT_SIZE;
        size.value = std::stoi(number_value);
    }

    return size;
}

color_value_t StylizedNode::create_color_value(const std::string& value)
{
    color_value_t color;
    if (value.empty())
        return color;

    /* TODO: support rgb() and constants */
    color.hex_code = value;
    std::string hex_value;
    for (const auto& c : value) {
        if (c != '#')
            hex_value += c;
    }
    color.exists = true;
    /* sscanf(hex_value.c_str(), "%02x%02x%02x", &color.r, &color.g, &color.b); */
    return color;
}

size_value_t StylizedNode::get_size_from_decleration(const std::string& name, const std::string fallback)
{
    auto size = create_size_value(m_style_declerations[name]);
    if ((size.unit == AUTO) && (!fallback.empty()))
        size = create_size_value(m_style_declerations[fallback]);
    return size;
}

color_value_t StylizedNode::get_color_from_decleration(const std::string& name, const std::string fallback)
{
    auto color = create_color_value(m_style_declerations[name]);
    if ((!color.exists) && (!fallback.empty()))
        color = create_color_value(m_style_declerations[fallback]);
    return color;
}

int StylizedNode::get_font_style()
{
    if (!m_style_declerations.contains("font-style"))
        return FC_SLANT_ROMAN;

    std::string style = m_style_declerations["font-style"];
    if (style == "italic")
        return FC_SLANT_ITALIC;
    if (style == "oblique")
        return FC_SLANT_OBLIQUE;
    return FC_SLANT_ROMAN;
}

int StylizedNode::get_font_weight()
{
    /* TODO: support weight int values */
    if (!m_style_declerations.contains("font-weight"))
        return FC_WEIGHT_NORMAL;

    std::string weight = m_style_declerations["font-weight"];
    if (weight == "bold")
        return FC_WEIGHT_BOLD;
    if (weight == "lighter")
        return FC_WEIGHT_LIGHT;
    if (weight == "bolder")
        return FC_WEIGHT_EXTRABOLD;
    return FC_WEIGHT_NORMAL;
}

size_value_t StylizedNode::get_font_size()
{
    auto size = StylizedNode::get_size_from_decleration("font-size");
    if (size.unit == AUTO)
        size.value = 13;
    return size;
}

void StylizedNode::get_font_dimensions(int& width, int& height)
{
    auto text = static_cast<DOM::Text*>(m_node)->text();
    XC::get_font_dimensions(m_window, text.c_str(), get_font_family().c_str(), 
            get_font_size().value, get_font_weight(), get_font_style(), &width, &height);
}

std::string StylizedNode::get_font_family()
{
    if (!style_declerations().contains("font-family"))
        return "Arial";
    return style_declerations().at("font-family");
}

void StylizedNode::compute_display_type()
{
    auto node_display = m_style_declerations["display"];
    if (node_display == "none")
        m_display_type = NONE;
    if (node_display == "block")
        m_display_type = BLOCK_DISPLAY;
    if (node_display == "inline")
        m_display_type = INLINE_DISPLAY;
}

void StylizedNode::inherit_style(const std::map<std::string, std::string>& parent_style_declerations)
{
    for (const auto& inherit : {"color", "font-size", "font-family", "font-weight", "font-style"}) {
        if (!parent_style_declerations.contains(inherit))
            continue;
        if ((m_style_declerations.contains(inherit)) && (m_style_declerations[inherit] != "inherit"))
            continue;
        m_style_declerations[inherit] = parent_style_declerations.at(inherit);
    }

    for (const auto& child : m_children) 
        child->inherit_style(m_style_declerations);
}

void StylizedNode::compute_inline_style(CSS::Parser* css_parser)
{
    if (node()->is_element()) {
        if (static_cast<DOM::Element*>(m_node)->attributes().contains("style")) {
            auto style = static_cast<DOM::Element*>(m_node)->attributes().at("style");
            auto rule = css_parser->parse_snippet(style);
            for (const auto& decleration : rule.declerations())
                m_style_declerations[decleration.name] = decleration.value;
        }
    }

    for (const auto& child : m_children)
        child->compute_inline_style(css_parser);
}

void StylizedNode::compute_style()
{
    /* compute style based on the matched rules and their specificity */
    for (uint8_t s = CSS::Specificity::NO_SPECIFICITY; s <= CSS::Specificity::MAX_SPECIFICITY; s++) {
        for (const auto& rule : m_style_rules) {
            if ((rule->specificity() != s) || (m_node->is_text()))
                continue; 

            for (const auto& decleration : rule->declerations()) {
                m_style_declerations[decleration.name] = decleration.value;
            }
        }
    }

    compute_display_type();
}

void StylizedNode::match_style_rule(CSS::Rule* rule)
{
    for (const auto& selector : rule->selectors()) {
        switch (selector.type) {
        case CSS::TAG_NAME_SELECTOR :
            if (!m_node->is_element())
                continue;
            if (static_cast<DOM::Element*>(m_node)->tag_name() == selector.value)
                m_style_rules.push_back(rule);
            break;

        case CSS::UNIVERSAL_SELECTOR :
            m_style_rules.push_back(rule);
            break;

        case CSS::CLASS_SELECTOR :
            if (!m_node->is_element())
                continue;
            if (static_cast<DOM::Element*>(m_node)->has_class(selector.value))
                m_style_rules.push_back(rule);
            break;

        case CSS::ID_SELECTOR :
            if (!m_node->is_element())
                continue;
            if (static_cast<DOM::Element*>(m_node)->has_id(selector.value))
                m_style_rules.push_back(rule);
            break;
        }
    }
}

void StylizedNode::match_style_rules()
{
    for (const auto& rule : m_stylesheet->rules())
        match_style_rule(rule);
}
