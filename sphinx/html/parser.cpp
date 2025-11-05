#include "parser.hpp"
#include <log.hpp>

using namespace HTML;

Parser::Parser(const std::string& html)
{
    m_html = html;
}

Parser::~Parser()
{
    delete m_root;
}

std::vector<DOM::Element*> Parser::find_elements(std::string tag_name)
{
    std::vector<DOM::Element*> elements;
    if (m_root == nullptr)
        return elements;

    std::function<void(DOM::Node* node)> find = [&](DOM::Node* node) {
        if (node->type() == DOM::ELEMENT_NODE)
            if (static_cast<DOM::Element*>(node)->tag_name() == tag_name || tag_name.empty())
                elements.push_back(static_cast<DOM::Element*>(node));

        for (const auto& child : node->children())
            find(child);
    };

    find(m_root);
    return elements;
}

bool Parser::eof()
{
    if (m_position > m_html.size())
        return true;
    return false;
}

bool Parser::is_tag(std::string str)
{
    for (const auto& tag : s_tags)
        if (str == tag)
            return true;
    Log::warning("unknown tag encountered: " + str);
    return false;
}

char Parser::consume()
{
    m_position++;
    return m_html[m_position - 1];
}

char Parser::seek(int pos)
{
    if ((m_position + pos) > m_html.size())
        return 0;
    return m_html[m_position + pos];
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
        if ((seek() == stop) || (eof()))
            break;
        value += consume();
    }

    if (next)
        consume();
    return value;
}

std::string Parser::consume_until(const char* stop, bool next)
{
    std::string value = {};
    while (true) {
        for (size_t i = 0; i < strlen(stop); i++)
            if (seek() == stop[i])
                return value;
        if (eof())
            return value;
        value += consume();
    }
    if (next)
        consume();
    return value;
}

bool Parser::consume_if(const char* text)
{
    for (size_t i = 0; i < strlen(text); i++) {
        if ((m_position + i) > m_html.size())
            return false;

        if (text[i] != m_html[m_position + i])
            return false;
    }

    m_position += strlen(text);
    return true;
}

bool Parser::parse_attribute(DOM::Element* element)
{
    std::string attribute;
    std::string value;

    attribute = consume_until('=');
    char quote = 0;

    while (char c = consume()) {
        if ((c == '"' || c == '\'') && (quote == 0)) {
            quote = c;
            continue;
        }
        else if (c == quote)
            break;
        value += c;
    }

    return element->add_attribute(attribute, value);
}

bool Parser::parse_attributes(DOM::Element* element)
{
    while (!eof()) {
        consume_whitespaces();
        switch(seek()) {
        case '>':
            consume();
            return true;

        default:
            parse_attribute(element);
            break;
        }
    }
    return false;
}

DOM::Element* Parser::parse_element()
{
    auto element = new DOM::Element({}, {});

    element->set_tag_name(consume_until("\n >"));

    bool unknown_tag = true;
    for (const auto& tag : s_tags)
        if (element->tag_name() == tag)
            unknown_tag = false;
    if (unknown_tag)
        Log::warning("encountered unknown tag '" + element->tag_name() + "'");

    parse_attributes(element);
    parse_nodes(element);

    return element;
}

DOM::Text* Parser::parse_text()
{
    auto text = new DOM::Text({});
    text->set_text(consume_until('<', false) + " ");
    return text;
}

void Parser::parse_nodes(DOM::Node* node)
{
    while (!eof()) {
        consume_whitespaces();

        switch(seek()) {
        case '<':
            consume();
            if (seek() == '/') {
                /* FIXME: what are we closing? */
                consume_until('>');
                return;
            }

            node->add_child(parse_element());
            break;

        default:
            node->add_child(parse_text());
            break;
        }
    }
}

DOM::Node* Parser::parse()
{
    if (m_html.empty())
        return nullptr;
    consume_until('<');
    m_root = parse_element();
    return m_root;
}
