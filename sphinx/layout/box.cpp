#include "box.hpp"

using namespace Layout;

Box::Box(StylizedNode* node)
{
    m_is_anonymous = (node == nullptr);
    if (m_is_anonymous)
        return;

    m_node = node;
    m_display_type = node->display_type();
    create_children();
}

Box::~Box()
{
    remove_children();    
}

void Box::create_children()
{
    Box* inline_container = nullptr;
    bool only_inline_children = true;

    for (const auto& child : m_node->children())
        if (!child->is_inline_display())
            only_inline_children = false;

    for (const auto& child : m_node->children()) {
        if (child->is_none_display())
            continue;

        auto box = new Box(child);
        box->set_has_parent(true);

        if (child->is_inline_display() && !only_inline_children) {
            if (inline_container == nullptr) {
                inline_container = new Box(nullptr);
                add_child(inline_container);
            }
            inline_container->add_child(box);
        } else {
            add_child(box);
            inline_container = nullptr;
        }
    }
}

void Box::remove_children()
{
    for (auto& child : m_children)
        delete child;
    m_children.clear();
}

void Box::add_child(Box* box)
{
    if (!box->is_anonymous())
        if (!box->node()->node()->is_text())
            m_has_only_text_nodes = false;

    m_children.push_back(box);
}

rectangle_t Box::border_size()
{
    rectangle_t total_size;
    total_size.x = m_rectangle.x - m_border.left - m_padding.left;
    total_size.y = m_rectangle.y - m_border.top - m_padding.top;
    total_size.width = m_rectangle.width + m_border.left +
        m_border.right + m_padding.left + m_padding.right;
    total_size.height = m_rectangle.height + m_border.top + 
        m_border.bottom + m_padding.top + m_padding.bottom;
    return total_size;
}

rectangle_t Box::size()
{
    rectangle_t total_size;
    auto size = border_size();
    total_size.x = size.x - m_margin.left;
    total_size.y = size.y - m_margin.top;
    total_size.width = size.width + m_margin.left + m_margin.right;
    total_size.height = size.height + m_margin.top + m_margin.bottom;
    return total_size;
}

bool Box::compare_rectangles(rectangle_t rx, rectangle_t ry, char exclude)
{
    if ((rx.x == ry.x || exclude == 'x') 
        && (rx.y == ry.y || exclude == 'y') 
        && (rx.width == ry.width || exclude == 'w') 
        && (rx.height == ry.height || exclude == 'h'))
        return true;
    return false;
}

void Box::set_viewport(rectangle_t viewport)
{
    m_viewport = viewport;
    for (const auto& child : m_children)
        child->set_viewport(viewport);
}

void Box::compute_size(rectangle_t containing_box)
{
    if (!m_has_parent)
        containing_box.height = 0;

    m_rectangle = { 0, 0, 0, 0};
    m_margin = { 0, 0, 0, 0};
    m_border = { 0, 0, 0, 0};
    m_padding = { 0, 0, 0, 0};

    switch (m_display_type) {
    case BLOCK_DISPLAY :
        if (is_anonymous()) {
            m_rectangle.x = containing_box.x;
            m_rectangle.y = containing_box.y + containing_box.height;
        } else {
            compute_layout_block_width(containing_box);
            compute_layout_block_position(containing_box);
        }
        compute_layout_block_height(containing_box);
        break;

    case INLINE_DISPLAY :
        compute_layout_inline_position(containing_box);
        compute_layout_inline_size(containing_box);
        break;
    }
}

void Box::compute_layout_block_text_height()
{
    if (is_anonymous())
        return;

    auto height = m_node->get_size_from_decleration("height");
    if (height.unit != AUTO)
        return;

    if (m_node->node()->children().empty())
        return;

    if (m_node->node()->children()[0]->is_text())
        m_rectangle.height = m_node->children()[0]->get_font_size().value;
}

void Box::compute_layout_block_height(rectangle_t containing_box)
{
    compute_layout_block_text_height();

    bool change_height = true;
    if (!is_anonymous()) {
        auto height = m_node->get_size_from_decleration("height");
        if (height.unit != AUTO) {
            // TODO: convert to pixels
            m_rectangle.height = height.value;
            change_height = false;
        }
    }

    int child_height_offset = 0;
    int inline_x_offset = 0;
    rectangle_t parent_rectangle;

    for (auto& child : m_children) {
        parent_rectangle = m_rectangle;
        parent_rectangle.x += inline_x_offset;
        if (!change_height)
            parent_rectangle.height = child_height_offset;
        child->set_align_left(m_align_left);
        child->compute_size(parent_rectangle);

        if (child->display_type() == DisplayType::INLINE_DISPLAY) {
            inline_x_offset += child->inner_rectangle().width;
            if (child->inner_rectangle().height > m_rectangle.height)
                m_rectangle.height = child->inner_rectangle().height;
        } else if (change_height)
            m_rectangle.height = m_rectangle.height + child->size().height;
        child_height_offset += child->size().height;

        if (is_anonymous())
            m_rectangle.width = m_rectangle.width + child->size().width;
    }
}

void Box::compute_layout_block_width(rectangle_t containing_box)
{
    auto width = m_node->get_size_from_decleration("width");
    auto margin_right = m_node->get_size_from_decleration("margin-right", "margin");
    auto margin_left = m_node->get_size_from_decleration("margin-left", "margin");
    auto border_right = m_node->get_size_from_decleration("border-right-width", "border-width");
    auto border_left = m_node->get_size_from_decleration("border-left-width", "border-width");
    auto padding_right = m_node->get_size_from_decleration("padding-right", "padding");
    auto padding_left = m_node->get_size_from_decleration("padding-left", "padding");

    /* TODO: Convert from % to pixels */

    auto total_width = width.value + margin_right.value + margin_left.value + 
        border_right.value + border_left.value + padding_right.value + padding_left.value;
    int underflow = containing_box.width - total_width;
    bool width_unit = width.unit;

    if (width.unit != AUTO && margin_left.unit != AUTO && margin_right.unit != AUTO)
        margin_right = { margin_right.value + underflow, PIXEL_SIZE };
    else if (width.unit != AUTO && margin_left.unit != AUTO && margin_right.unit == AUTO)
        margin_right = { underflow, PIXEL_SIZE };
    else if (width.unit != AUTO && margin_left.unit == AUTO && margin_right.unit != AUTO)
        margin_left = { underflow, PIXEL_SIZE };

    if (width.unit == AUTO) {
        if (margin_right.unit == AUTO)
            margin_right = { 0, PIXEL_SIZE };
        if (margin_left.unit == AUTO)
            margin_left = { 0, PIXEL_SIZE };
        if (underflow >= 0) {
            width = { underflow, PIXEL_SIZE };
        } else {
            width = { 0, PIXEL_SIZE };
            margin_right = { margin_right.value + underflow, PIXEL_SIZE };
        }
    }

    if (width.unit != AUTO && margin_left.unit == AUTO && margin_right.unit == AUTO && !m_align_left) {
        margin_right = { underflow / 2, PIXEL_SIZE };
        margin_left = { underflow / 2, PIXEL_SIZE };
    }

    if (width_unit != AUTO)
        for (const auto& child : m_children)
            child->set_align_left(false);

    m_rectangle.width = width.value;
    m_margin.right = margin_right.value;
    m_margin.left = margin_left.value;
    m_border.right = border_right.value;
    m_border.left = border_left.value;
    m_padding.right = padding_right.value;
    m_padding.left = padding_left.value;
}

void Box::compute_layout_block_position(rectangle_t containing_box)
{
    m_margin.top = m_node->get_size_from_decleration("margin-top", "margin").value;
    m_margin.bottom = m_node->get_size_from_decleration("margin-bottom", "margin").value;
    m_border.top = m_node->get_size_from_decleration("border-top-width", "border-width").value;
    m_border.bottom = m_node->get_size_from_decleration("border-bottom-width", "border-width").value;
    m_padding.top = m_node->get_size_from_decleration("padding-top", "padding").value;
    m_padding.bottom = m_node->get_size_from_decleration("padding-bottom", "padding").value;

    m_rectangle.x = containing_box.x + m_margin.left + m_border.left + m_padding.left;
    m_rectangle.y = containing_box.height + containing_box.y + m_margin.top + m_border.top + m_padding.top;
}

void Box::compute_layout_inline_size(rectangle_t containing_box)
{
    if (m_node->node()->is_text()) {
        m_node->get_font_dimensions(m_rectangle.width, m_rectangle.height);
    }

    compute_layout_inline_position(containing_box);

    for (auto& child : m_children) {
        child->compute_size(m_rectangle);
        m_rectangle.width = m_rectangle.width + child->size().width;
        if (m_rectangle.height < child->size().height)
            m_rectangle.height = child->size().height;
    }
}

void Box::compute_layout_inline_position(rectangle_t containing_box)
{
    m_rectangle.y = containing_box.y;
    m_rectangle.x = containing_box.x;

    if (!m_has_parent)
        m_rectangle.x = 0;
}
