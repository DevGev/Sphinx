#include "engine.hpp"
#include "style.hpp"

using namespace Renderer;

Engine::Engine(std::string content)
{
    m_window = XC::create_window(0, 0, 500, 500, "rgb:FF/FF/FF", "Sphinx");
    Log::interval();
    m_html_content = content;
    parse_content();
}

Engine::~Engine()
{
    delete m_html_parser;
    delete m_css_parser;
    delete m_root;
    delete m_style_root;
}

void Engine::parse_css_content(DOM::Node* dom_root)
{
    m_css_content = s_default_style;
    for (const auto& style_element:  m_html_parser->find_elements("style")) {
        if (style_element->children().empty())
            continue;
        if (style_element->children()[0]->type() != DOM::TEXT_NODE)
            continue;
        m_css_content += static_cast<DOM::Text*>(style_element->children()[0])->text();
    }

    m_css_parser = new CSS::Parser(m_css_content);
    CSS::Stylesheet* stylesheet = m_css_parser->parse();
    m_style_root = new Layout::StylizedNode(dom_root, stylesheet, m_window);
    m_style_root->compute_inline_style(m_css_parser);
    m_style_root->inherit_style({});
    m_root = new Layout::Box(m_style_root);
}

DOM::Node* Engine::parse_html_content()
{
    m_html_parser = new HTML::Parser(m_html_content);
    return m_html_parser->parse();
}

void Engine::parse_content()
{
    auto dom_root = parse_html_content();
    parse_css_content(dom_root);
}

color_value_t Engine::get_box_color(Layout::Box* box, const std::string name, const std::string fallback)
{
    color_value_t color;
    if (!box->is_anonymous())
        color = box->node()->get_color_from_decleration(name, fallback);
    return color;
}

void Engine::render_box(Layout::Box* box)
{
    /* background */
    auto border_box = box->border_size();
    display_command_t render_box_command;
    render_box_command.type = RECTANGLE_DRAW;
    render_box_command.color = get_box_color(box, "background-color", "background");
    render_box_command.rectangle = border_box;
    if (render_box_command.color.exists)
        m_display_list.push_back(render_box_command);

    render_box_borders(box);
    render_box_text(box);

    for (auto& child : box->children())
        render_box(child);
}

void Engine::render_box_text(Layout::Box* box)
{
    if (box->is_anonymous())
        return;
    if (!box->node()->node()->is_text())
        return;

    display_command_t render_text_command;
    render_text_command.type = TEXT_DRAW;
    render_text_command.color = get_box_color(box, "color");
    render_text_command.rectangle = box->inner_rectangle();
    render_text_command.text.value = static_cast<DOM::Text*>(box->node()->node())->text();
    render_text_command.text.size = box->node()->get_font_size().value;
    render_text_command.text.family = box->node()->get_font_family();
    render_text_command.text.weight = box->node()->get_font_weight();
    render_text_command.text.slant = box->node()->get_font_style();
    m_display_list.push_back(render_text_command);
}

void Engine::render_box_borders(Layout::Box* box)
{
    auto border_box = box->border_size();

    /* left border */
    display_command_t render_left_border = {
        RECTANGLE_DRAW,
        get_box_color(box, "border-left-color", "border-color"),
        { border_box.x, border_box.y, box->border().left, border_box.height }, {}
    };
    if (render_left_border.color.exists)
        m_display_list.push_back(render_left_border);

    /* right border */
    display_command_t render_right_border = {
        RECTANGLE_DRAW,
        get_box_color(box, "border-right-color", "border-color"),
        { border_box.x + border_box.width - box->border().right, border_box.y, box->border().right, border_box.height }, {}
    };
    if (render_right_border.color.exists)
        m_display_list.push_back(render_right_border);

    /* top border */
    display_command_t render_top_border = {
        RECTANGLE_DRAW,
        get_box_color(box, "border-top-color", "border-color"),
        { border_box.x, border_box.y, border_box.width, box->border().top, }, {}
    };
    if (render_top_border.color.exists)
        m_display_list.push_back(render_top_border);

    /* bottom border */
    display_command_t render_bottom_border = {
        RECTANGLE_DRAW,
        get_box_color(box, "border-bottom-color", "border-color"),
        { border_box.x, border_box.y + border_box.height - box->border().bottom, border_box.width, box->border().bottom, }, {}
    };
    if (render_bottom_border.color.exists)
        m_display_list.push_back(render_bottom_border);
}

void Engine::build_display_list()
{
    m_display_list.clear();
    render_box(m_root);
}

void Engine::render_display_list()
{
    for (const auto& display_command : m_display_list) {
        color_value_t color;
        auto rect = display_command.rectangle;

        switch (display_command.type) {
        case RECTANGLE_DRAW :
            XC::set_color(m_window, display_command.color.hex_code.c_str());
            XC::draw_rectangle(m_window, rect.x, rect.y, rect.width, rect.height);
            break;

        case TEXT_DRAW :
            XC::set_font(m_window, display_command.text.family.c_str(), display_command.text.size, display_command.text.weight, display_command.text.slant);
            if (display_command.color.exists)
                XC::set_color(m_window, display_command.color.hex_code.c_str());
            XC::draw_text(m_window, rect.x, rect.y, display_command.text.value.c_str());
            break;
        }
    }
}

bool Engine::update()
{
    auto event = XC::next_event(m_window);

    if (XC::is_key_pressed(event, XK_Escape))
        return false;

    if (event.event.type == ConfigureNotify) {
        m_root->set_viewport({ 0, 0, event.event.xconfigure.width, event.event.xconfigure.height });
        m_root->compute_size(m_root->viewport());
        build_display_list();
    }

    XC::clear(m_window);
    render_display_list();
    return true;
}

void Engine::run()
{
    m_root->set_viewport({ 0, 0, 500, 500 });
    m_root->compute_size(m_root->viewport());
    build_display_list();

    Log::info("done in " + Log::interval() + " seconds");

    XC::set_font(m_window, "Arial", 13, FC_WIDTH_NORMAL, FC_SLANT_ROMAN);
    XC::set_color(m_window, "#000000");

    m_window->running = true;
    while (m_window->running) {
        m_window->running = update();
    }

    XC::destroy(m_window);
}
