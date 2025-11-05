#pragma once

#include "node.hpp"

namespace Layout {
typedef struct rectangle {
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
} rectangle_t;

typedef struct edge {
    int left = 0;
    int right = 0;
    int top = 0;
    int bottom = 0;
} edge_t;

class Box {
private:
    std::vector<Box*> m_children;
    bool m_is_anonymous = false;
    bool m_has_only_text_nodes = true;
    bool m_align_left = true;
    bool m_has_parent = false;
    StylizedNode* m_node = nullptr;
    DisplayType m_display_type = BLOCK_DISPLAY;

    rectangle_t m_viewport;
    rectangle_t m_rectangle;
    edge_t m_margin;
    edge_t m_border;
    edge_t m_padding;

    void compute_layout_block_position(rectangle_t containing_box);
    void compute_layout_block_width(rectangle_t containing_box);
    void compute_layout_block_height(rectangle_t containing_box);
    void compute_layout_block_text_height();

    void compute_layout_inline_size(rectangle_t containing_box);
    void compute_layout_inline_position(rectangle_t containing_box);
    
public:
    Box(StylizedNode* node);
    ~Box();

    void set_viewport(rectangle_t viewport);
    void compute_size(rectangle_t containing_box);
    void create_children();
    void add_child(Box* box);
    void remove_children();
    rectangle_t border_size();
    rectangle_t size();
    bool compare_rectangles(rectangle_t rx, rectangle_t ry, char exclude=0);

    void set_align_left(bool alignment) { m_align_left = alignment; }
    void set_has_parent(bool parent) { m_has_parent = parent; }

    rectangle_t inner_rectangle() { return m_rectangle; }
    rectangle_t viewport() { return m_viewport; }
    edge_t margin() { return m_margin; }
    edge_t border() { return m_border; }
    edge_t padding() { return m_padding; }
    bool align_left() { return m_align_left; }
    bool is_anonymous() { return m_is_anonymous; }
    StylizedNode* node() { return m_node; }
    DisplayType display_type() { return m_display_type; }
    const std::vector<Box*>& children() { return m_children; }
};
}
