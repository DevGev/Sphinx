#pragma once

#include <html/dom/node.hpp>
#include <html/dom/element.hpp>
#include <html/dom/text.hpp>
#include <functional>
#include <iostream>
#include <string.h>
#include <memory>

constexpr const char* s_tags[] = { 
    "html", "head", "title", "body", "style", "em",
    "h1", "h2", "h3", "h4", "h5", "h6", "div", "span",
    "p", "a", "b", "i"
};

namespace HTML {
class Parser {
private:
    std::string m_html;
    uint16_t m_position = 0;
    DOM::Node* m_root = nullptr;

    bool eof();
    bool is_tag(std::string str);
    char consume();
    char seek(int pos = 0);
    void consume_whitespaces();
    std::string consume_until(char stop, bool next=true);
    std::string consume_until(const char* stop, bool next=true);
    bool consume_if(const char* text);

    DOM::Element* parse_element();
    DOM::Text* parse_text();
    void parse_nodes(DOM::Node* element);
    bool parse_attributes(DOM::Element* element);
    bool parse_attribute(DOM::Element* element);

public:
    Parser(const std::string& html);
    ~Parser();

    DOM::Node* parse();
    std::vector<DOM::Element*> find_elements(std::string tag_name={});

    DOM::Node* root() { return m_root; }
    const std::string& html() { return m_html; }
};
}
