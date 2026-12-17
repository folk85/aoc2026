#pragma once

#include <cstdint>
#include <iosfwd>
#include <string_view>

std::uint64_t partially_repaired_print_time(std::string_view board);
std::uint64_t partially_repaired_print_time(std::istream& input);
std::uint64_t fully_repaired_print_time(std::string_view board);
std::uint64_t fully_repaired_print_time(std::istream& input);
