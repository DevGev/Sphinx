#include "text.hpp"

using namespace DOM;

Text::Text(const std::string& text)
{
    m_type = TEXT_NODE;
    m_text = text;
}

Text::~Text()
{
    remove_children();
}

void Text::validate()
{
    if (m_text.empty())
        return;

    std::string valid_text;
    char before = 0;
    for (const auto& c : m_text) {
        if (c == ' ' && before == ' ') continue;
        if (c == '\n') continue;
        valid_text += c;
        before = c;
    }

    m_text = valid_text;
}

bool Text::set_text(const std::string& text)
{
    m_text = text;
    validate();
    return true;
}
