#pragma once

#include <renderer/xc.h>
#include <css/stylesheet.hpp>
#include <css/rule.hpp>
#include <css/types.hpp>
#include <css/parser.hpp>
#include <html/dom/node.hpp>
#include <html/dom/element.hpp>
#include <html/dom/text.hpp>
#include <vector>
#include <algorithm>
#include <cctype>

namespace Layout {

class StylizedNode {
private:
    std::vector<StylizedNode*> m_children;
    std::vector<CSS::Rule*> m_style_rules;
    std::map<std::string, std::string> m_style_declerations;

    size_value_t create_size_value(const std::string& value);
    color_value_t create_color_value(const std::string& value);

    DOM::Node* m_node; 
    DisplayType m_display_type = INLINE_DISPLAY;
    CSS::Stylesheet* m_stylesheet;
    XC::xwindow* m_window;

public:
    StylizedNode(DOM::Node* node, CSS::Stylesheet* stylesheet, XC::xwindow* window);
    ~StylizedNode();

    void compute_size();
    void compute_style();
    void compute_display_type();
    void match_style_rule(CSS::Rule* rule);
    void match_style_rules();
    void reset_style_rules();

    void add_child(StylizedNode* child);
    void remove_children();
    void compute_inline_style(CSS::Parser* css_parser);
    void inherit_style(const std::map<std::string, std::string>& parent_style_declerations);

    color_value_t get_color_from_decleration(const std::string& name, const std::string fallback = {});
    size_value_t get_size_from_decleration(const std::string& name, const std::string fallback = {});
    DisplayType display_type() { return m_display_type; }
    bool is_inline_display() { return (display_type() == INLINE_DISPLAY); }
    bool is_block_display() { return (display_type() == BLOCK_DISPLAY); }
    bool is_none_display() { return (display_type() == NONE); }
    size_value_t get_font_size();
    void get_font_dimensions(int& width, int& height);
    std::string get_font_family();
    int get_font_weight();
    int get_font_style();

    const std::vector<StylizedNode*>& children() { return m_children; }
    const std::vector<CSS::Rule*>& style_rules() { return m_style_rules; }
    const std::map<std::string, std::string>& style_declerations() { return m_style_declerations; }
    DOM::Node* node() { return m_node; }
    CSS::Stylesheet* stylesheet() { return m_stylesheet; }
};
}
