#include "node.hpp"

using namespace DOM;

void Node::remove_children()
{
    for (auto child : m_children)
        delete child;
    m_children.clear();
}

void Node::add_child(Node* child)
{
    m_children.emplace_back(child);
}
