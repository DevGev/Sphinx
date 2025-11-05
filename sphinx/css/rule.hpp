#pragma once

#include <vector>
#include <string>

namespace CSS {
enum Specificity : uint8_t {
    NO_SPECIFICITY = 0,
    TAG_NAME_SPECIFICITY = 1,
    CLASS_SPECIFICITY = 2,
    ID_SPECIFICITY = 3,
    INLINE_SPECIFICITY = 4,
    MAX_SPECIFICITY = 5,
};

enum SelectorType {
    INVALID,
    UNIVERSAL_SELECTOR,
    TAG_NAME_SELECTOR,
    ID_SELECTOR,
    CLASS_SELECTOR,
    ATTRIBUTE_SELECTOR,
    PSEUDO_CLASS_SELECTOR,
    PSEUDO_ELEMENT_SELECTOR,
};

typedef struct selector {
    SelectorType type;
    std::string value;
} selector_t;

typedef struct decleration {
    std::string name;
    std::string value;
} decleration_t;

class Rule {
private:
    std::vector<selector_t> m_selectors;
    std::vector<decleration_t> m_declerations;
    uint8_t m_specificity = 0;

public:
    Rule();
    ~Rule();

    bool validate_selector(selector_t& selector);
    bool add_selector(selector_t selector);
    bool add_decleration(decleration_t decleration);

    uint8_t specificity() { return m_specificity; }
    const std::vector<selector_t>& selectors() { return m_selectors; }
    const std::vector<decleration_t>& declerations() { return m_declerations; }
};
}
