#pragma once

#include <cstdint>
#include <iosfwd>
#include <string_view>

std::uint64_t minimum_instructions_for_region(std::string_view region);
std::uint64_t minimum_instructions_product(std::istream& input);
std::uint64_t minimum_broadcast_instructions_for_region(std::string_view region);
std::uint64_t minimum_broadcast_instructions_product(std::istream& input);
