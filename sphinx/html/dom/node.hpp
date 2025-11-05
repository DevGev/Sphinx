#pragma once

#include <vector>
#include <memory>
#include <iostream>

namespace DOM {
enum NodeType {
    INVALID,
    ELEMENT_NODE,
    ATTRIBUTE_NODE,
    TEXT_NODE,
    CDATA_SECTION_NODE,
    ENTITY_REFERENCE_NODE,
    ENTITY_NODE,
    PROCESSING_INSTRUCTION_NODE,
    COMMENT_NODE,
    DOCUMENT_NODE,
    DOCUMENT_TYPE_NODE,
    DOCUMENT_FRAGMENT_NODE,
    NOTATION_NODE
};

class Node {
protected:
    std::vector<Node*> m_children;
    NodeType m_type { NodeType::INVALID };

public:
    Node() {};
    virtual ~Node() {};

    void add_child(Node* child);
    void remove_children();
    const std::vector<Node*>& children() { return m_children; }
    bool is_element() { return m_type == NodeType::ELEMENT_NODE; }
    bool is_text() { return m_type == NodeType::TEXT_NODE; }
    NodeType type() { return m_type; }
};
}
