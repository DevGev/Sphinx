#include "parser.hpp"

using namespace CSS;

Parser::Parser(const std::string& css)
{
    m_css = css;
    m_stylesheet = new Stylesheet();
}

Parser::~Parser()
{
    delete m_stylesheet;
}

bool Parser::eof()
{
    if (m_position > m_css.size())
        return true;
    return false;
}

char Parser::consume()
{
    m_position++;
    return m_css[m_position - 1];
}

char Parser::seek(int pos)
{
    if ((m_position + pos) > m_css.size())
        return 0;
    return m_css[m_position + pos];
}

void Parser::consume_whitespaces()
{
    while ((seek() == ' ') || (seek() == '\n'))
        consume();
}

std::string Parser::consume_until(char stop, bool next)
{
    std::string value = {};
    while (true) {
        char c = seek();
        if ((c == stop) || (eof()))
            break;
        value += consume();
    }

    if (next)
        consume();
    return value;
}

bool Parser::consume_if(const char* text)
{
    for (size_t i = 0; i < strlen(text); i++) {
        if ((m_position + i) > m_css.size())
            return false;

        if (text[i] != m_css[m_position + i])
            return false;
    }

    m_position += strlen(text);
    return true;
}

bool Parser::parse_decleration(decleration_t& decleration)
{
    decleration.name = consume_until(':');
    consume_whitespaces();
    decleration.value = consume_until(';');
    return true;
}

bool Parser::parse_declerations(Rule* rule)
{
    decleration_t decleration;

    while (!eof()) {
        consume_whitespaces();
        if (seek() == '}') {
            consume();
            break;
        }
        parse_decleration(decleration);
        rule->add_decleration(decleration);
        decleration.name = {};
        decleration.value = {};
    }
    return true;
}

bool Parser::parse_selectors(Rule* rule)
{
    selector_t selector;

    while (!eof()) {
        consume_whitespaces();
        auto c = seek();
        switch (c) {
        case ',' :
            rule->validate_selector(selector);
            rule->add_selector(selector);
            selector.value.clear();
            break;

        case '{' :
            rule->validate_selector(selector);
            rule->add_selector(selector);
            selector.value.clear();
            consume();
            return true;

        default :
            selector.value += c;
            break;
        }
        consume();
    }

    return false;
}

bool Parser::parse_rule()
{
    Rule* rule = new Rule();
    parse_selectors(rule);
    parse_declerations(rule);
    return m_stylesheet->add_rule(rule);
}

bool Parser::parse_rules()
{
    while (!eof()) {
        consume_whitespaces();
        if (seek() == 0)
            break;
        parse_rule();
    }
    return true;
}

Stylesheet* Parser::parse()
{
    if (m_css.empty())
        return m_stylesheet;
    parse_rules();
    return m_stylesheet;
}

Rule Parser::parse_snippet(std::string snippet)
{
    Rule snippet_rule;
    m_position = 0;
    m_css = snippet;
    parse_declerations(&snippet_rule);
    m_css.clear();
    m_position = 0;
    return snippet_rule;
}
