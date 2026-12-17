#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>
#include <string_view>

std::string generate_password(std::string_view seed, std::uint64_t password_start,
                              std::uint64_t password_length);
std::string generate_password_for_document(std::istream& input);
std::string generate_password_for_document_part_two(std::istream& input);
