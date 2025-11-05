#pragma once

#include <css/rule.hpp>
#include <vector>

namespace CSS {
class Stylesheet {
private:
    std::vector<Rule*> m_rules = {};

public:
    Stylesheet();
    ~Stylesheet();

    bool add_rule(Rule* rule);

    const std::vector<Rule*>& rules() { return m_rules; }
};
}
