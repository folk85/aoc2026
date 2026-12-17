#pragma once

#include <cstdint>
#include <iosfwd>

std::int64_t execute_warehouse_program(std::istream& input, std::int64_t item);
std::uint64_t count_warehouse_locations(std::istream& input, std::int64_t item);
