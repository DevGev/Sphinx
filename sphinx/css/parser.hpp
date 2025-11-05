#pragma once

#include "stylesheet.hpp"
#include "rule.hpp"
#include <iostream>
#include <string.h>
#include <memory>

namespace CSS {
class Parser {
private:
    std::string m_css;
    uint16_t m_position = 0;
    Stylesheet* m_stylesheet = nullptr;

    bool eof();
    char consume();
    char seek(int pos = 0);
    void consume_whitespaces();
    std::string consume_until(char stop, bool next=true);
    bool consume_if(const char* text);

    bool parse_decleration(decleration_t& decleration);
    bool parse_declerations(Rule* rule);
    bool parse_selectors(Rule* rule);
    bool parse_rule();
    bool parse_rules();

public:
    Parser(const std::string& css);
    ~Parser();

    Stylesheet* parse();
    Rule parse_snippet(std::string snippet);

    Stylesheet* root() { return m_stylesheet; }
    const std::string& html() { return m_css; }
};
}
