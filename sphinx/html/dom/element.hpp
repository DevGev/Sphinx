#pragma once

#include "node.hpp"
#include <string>
#include <map>

namespace DOM {
class Element : public Node {
private:
    std::string m_tag_name;
    /* TODO: named node map https://dom.spec.whatwg.org/#interface-namednodemap */
    std::map<std::string, std::string> m_attributes;

public:
    Element(const std::string& tag, std::map<std::string, std::string> attributes);
    ~Element();

    bool add_attribute(const std::string& attribute, const std::string& value);
    bool set_tag_name(const std::string& tag_name);
    bool has_class(const std::string& class_name);
    bool has_id(const std::string& id_name);

    const std::map<std::string, std::string>& attributes() { return m_attributes; }
    const std::string& tag_name() { return m_tag_name; }
};
}
