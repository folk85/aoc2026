#pragma once

#include <cstdint>
#include <iosfwd>
#include <string_view>

struct Point {
    std::int64_t x;
    std::int64_t y;

    friend bool operator==(Point left, Point right) {
        return left.x == right.x && left.y == right.y;
    }
};

Point resolve_location(std::istream& input, std::string_view name);
