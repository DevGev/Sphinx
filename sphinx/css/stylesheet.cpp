#include "stylesheet.hpp"

using namespace CSS;

Stylesheet::Stylesheet()
{
}

Stylesheet::~Stylesheet()
{
    for (auto rule : m_rules)
        delete rule;
    m_rules.clear();
}

bool Stylesheet::add_rule(Rule* rule)
{
    m_rules.push_back(rule);
    return true;
}
