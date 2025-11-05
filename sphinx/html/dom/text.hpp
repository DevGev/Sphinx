#pragma once

#include "node.hpp"
#include <string>

namespace DOM {
class Text : public Node {
private:
    std::vector<Node*> m_children = {};
    std::string m_text;

public:
    Text(const std::string& text);
    ~Text();

    void validate();
    bool set_text(const std::string& text);

    const std::string& text() { return m_text; }
};
}
