#include "rule.hpp"

using namespace CSS;

Rule::Rule()
{
}

Rule::~Rule()
{
    m_selectors.clear();
    m_declerations.clear();
}

bool Rule::add_selector(selector_t selector)
{
    m_selectors.push_back(selector);
    return true;
}

bool Rule::add_decleration(decleration_t decleration)
{
    m_declerations.push_back(decleration);
    return true;
}

bool Rule::validate_selector(selector_t& selector)
{
    selector.type = INVALID;
    if (selector.value.empty())
        return false;

    switch (selector.value[0]) {
    case '#' :
        selector.value.erase(0, 1);
        selector.type = ID_SELECTOR;
        m_specificity = ID_SPECIFICITY;
        break;
    case '.' :
        selector.value.erase(0, 1);
        selector.type = CLASS_SELECTOR;
        m_specificity = CLASS_SPECIFICITY;
        break;
    case '*' :
        selector.type = UNIVERSAL_SELECTOR;
        m_specificity = NO_SPECIFICITY;
        break;
    default :
        selector.type = TAG_NAME_SELECTOR;
        m_specificity = TAG_NAME_SPECIFICITY;
        break;
    }

    return true;
}
