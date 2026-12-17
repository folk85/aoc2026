#include "solver.hpp"

#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

constexpr std::string_view colors = "roygbv";

void validate_barcode(std::string_view barcode) {
    if (barcode.empty()) {
        throw std::invalid_argument("Barcode must not be empty.");
    }
    for (const char color : barcode) {
        if (color != '?' && colors.find(color) == std::string_view::npos) {
            throw std::invalid_argument("Barcode contains an unknown color.");
        }
    }
}

bool has_period(std::string_view barcode, std::size_t period) {
    const std::size_t length = barcode.size();
    if (period > length / 2) {
        for (std::size_t position = 0; position < length - period; ++position) {
            const char first = barcode[position];
            const char repeated = barcode[position + period];
            if (first != '?' && repeated != '?' && first != repeated) {
                return false;
            }
        }
        return true;
    }

    std::vector<char> instructions(period, '\0');
    for (std::size_t position = 0; position < period; ++position) {
        if (barcode[position] != '?') {
            instructions[position] = barcode[position];
        }
    }

    for (std::size_t position = period; position < length; ++position) {
        const char color = barcode[position];
        if (color == '?') {
            continue;
        }

        char& instruction = instructions[position % period];
        if (instruction != '\0' && instruction != color) {
            return false;
        }
        instruction = color;
    }
    return true;
}

}

std::uint64_t minimum_instructions(std::string_view barcode) {
    validate_barcode(barcode);

    for (std::size_t period = 1; period <= barcode.size(); ++period) {
        if (has_period(barcode, period)) {
            return static_cast<std::uint64_t>(period);
        }
    }

    return static_cast<std::uint64_t>(barcode.size());
}

std::uint64_t total_minimum_instructions(std::istream& input) {
    std::uint64_t total = 0;
    std::size_t barcode_count = 0;
    std::string barcode;
    while (std::getline(input, barcode)) {
        if (!barcode.empty() && barcode.back() == '\r') {
            barcode.pop_back();
        }
        total += minimum_instructions(barcode);
        ++barcode_count;
    }

    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Failed to read the barcodes.");
    }
    if (barcode_count == 0) {
        throw std::invalid_argument("At least one barcode is required.");
    }
    return total;
}

std::uint64_t minimum_instructions_for_document(std::istream& input) {
    std::string barcode;
    char character;
    while (input.get(character)) {
        if (character != '\n' && character != '\r') {
            barcode.push_back(character);
        }
    }

    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Failed to read the barcode document.");
    }
    return minimum_instructions(barcode);
}
