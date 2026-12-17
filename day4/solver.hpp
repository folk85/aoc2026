#pragma once

#include <cstdint>
#include <iosfwd>
#include <string_view>

std::uint64_t minimum_instructions(std::string_view barcode);
std::uint64_t total_minimum_instructions(std::istream& input);
std::uint64_t minimum_instructions_for_document(std::istream& input);
