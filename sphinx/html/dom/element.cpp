#include "element.hpp"

using namespace DOM;

Element::Element(const std::string& tag, std::map<std::string, std::string> attributes)
{
    m_type = ELEMENT_NODE;
    m_tag_name = tag;
    m_attributes = attributes;
}

Element::~Element()
{
    remove_children();
}

bool Element::add_attribute(const std::string& attribute, const std::string& value)
{
    m_attributes[attribute] = value;
    return true;
}

bool Element::set_tag_name(const std::string& tag_name)
{
    m_tag_name = tag_name;
    return true;
}

bool Element::has_class(const std::string& class_name)
{
    /* TODO: support multiple classes */
    if (m_attributes["class"] == class_name)
        return true;
    return false;
}

bool Element::has_id(const std::string& id_name)
{
    if (m_attributes["id"] == id_name)
        return true;
    return false;
}
