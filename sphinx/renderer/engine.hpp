#pragma once

#include "xc.h"
#include <layout/node.hpp>
#include <layout/box.hpp>
#include <html/parser.hpp>
#include <css/parser.hpp>
#include <iostream>
#include <log.hpp>
#include <vector>
#include <string>

namespace Renderer {
enum DisplayCommand {
    RECTANGLE_DRAW,
    TEXT_DRAW,
};

typedef struct text {
    std::string value = {};
    std::string family = "Arial";
    int weight = FC_WEIGHT_NORMAL;
    int slant = FC_SLANT_ROMAN;
    uint16_t size = 13;
} text_t;

typedef struct display_command {
    DisplayCommand type;
    color_value_t color;
    Layout::rectangle_t rectangle;
    text_t text;
} display_command_t;

class Engine {
private:
    std::vector<display_command_t> m_display_list;
    std::string m_html_content;
    std::string m_css_content;
    XC::xwindow* m_window;

    Layout::Box* m_root;
    Layout::StylizedNode* m_style_root;
    HTML::Parser* m_html_parser;
    CSS::Parser* m_css_parser;

    void parse_css_content(DOM::Node* dom_root);
    DOM::Node* parse_html_content();
    void parse_content();

    color_value_t get_box_color(Layout::Box* box, const std::string name, const std::string fallback = {});
    void render_box_borders(Layout::Box* box);
    void render_box(Layout::Box* box);
    void render_box_text(Layout::Box* box);
    void build_display_list();
    void render_display_list();
    bool update();

public:
    Engine(std::string content);
    ~Engine();

    void run();
};
}
