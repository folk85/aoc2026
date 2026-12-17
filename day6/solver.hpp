#pragma once

#include <cstdint>
#include <iosfwd>

struct Coordinates {
    std::int64_t x;
    std::int64_t y;
};

std::uint64_t middle_light_id(std::istream& input);
Coordinates light_coordinates(std::istream& input, std::uint64_t target,
    Coordinates id1, Coordinates id2, Coordinates id3);
