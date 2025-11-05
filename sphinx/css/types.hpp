#pragma once

#include <string>

enum DisplayType {
    NONE,
    INLINE_DISPLAY,
    BLOCK_DISPLAY,
};

enum SizeUnit {
    AUTO,
    PIXEL_SIZE,
    PERCENT_SIZE,
};

typedef struct size_value {
    int value = 0; // TODO: float
    SizeUnit unit = AUTO; 
} size_value_t;

typedef struct color_value {
    std::string hex_code;
    bool exists = false;
} color_value_t;
