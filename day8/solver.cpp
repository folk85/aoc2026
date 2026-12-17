#include "solver.hpp"

#include <istream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

void trim(std::string& text) {
    while (!text.empty() && (text.front() == ' ' || text.front() == '\r')) {
        text.erase(text.begin());
    }
    while (!text.empty() && (text.back() == ' ' || text.back() == '\r')) {
        text.pop_back();
    }
}

std::uint64_t parse_number(const std::string& text) {
    if (text.empty()) {
        throw std::invalid_argument("Missing password parameter.");
    }
    std::size_t parsed;
    const unsigned long long value = std::stoull(text, &parsed);
    if (parsed != text.size()) {
        throw std::invalid_argument("Invalid password parameter.");
    }
    return static_cast<std::uint64_t>(value);
}

bool triangular_number_at_most(std::uint64_t step, std::uint64_t limit) {
    if (step == 0) {
        return true;
    }
    if (step == std::numeric_limits<std::uint64_t>::max()) {
        return false;
    }

    std::uint64_t left = step;
    std::uint64_t right = step + 1;
    if (left % 2 == 0) {
        left /= 2;
    } else {
        right /= 2;
    }
    return left <= limit / right;
}

std::uint64_t triangular_number(std::uint64_t step) {
    std::uint64_t left = step;
    std::uint64_t right = step + 1;
    if (left % 2 == 0) {
        left /= 2;
    } else {
        right /= 2;
    }
    return left * right;
}

std::uint64_t first_step_after(std::uint64_t offset) {
    std::uint64_t low = 0;
    std::uint64_t high = 1;
    while (triangular_number_at_most(high, offset)) {
        low = high;
        high *= 2;
    }
    while (high - low > 1) {
        const std::uint64_t middle = low + (high - low) / 2;
        if (triangular_number_at_most(middle, offset)) {
            low = middle;
        } else {
            high = middle;
        }
    }
    return high;
}

char character_at(std::string_view seed, std::uint64_t index) {
    const std::uint64_t seed_length = static_cast<std::uint64_t>(seed.size());
    while (index >= seed_length) {
        const std::uint64_t offset = index - seed_length;
        const std::uint64_t step = first_step_after(offset);
        const std::uint64_t previous_steps = step - 1;
        const std::uint64_t previous_triangular = triangular_number(previous_steps);
        const std::uint64_t previous_offset = offset - previous_triangular;
        const std::uint64_t source_index =
            2 * previous_steps - previous_offset;
        const std::uint64_t previous_length = seed_length + previous_triangular;

        if ((step > 1 && seed_length < 2) || source_index >= previous_length) {
            throw std::invalid_argument("Seed cannot be extended far enough.");
        }
        index = source_index;
    }
    return seed[static_cast<std::size_t>(index)];
}

std::string generate_password_for_document(std::istream& input, bool part_two) {
    std::string seed;
    std::string start_text;
    std::string length_text;
    std::string line;
    while (std::getline(input, line)) {
        trim(line);
        const std::size_t colon = line.find(':');
        if (colon == std::string::npos) {
            continue;
        }
        std::string key = line.substr(0, colon);
        std::string value = line.substr(colon + 1);
        trim(key);
        trim(value);
        if (key == "Seed") {
            seed = value;
        } else if (key == "Password start") {
            start_text = value;
        } else if (key == "Password length") {
            length_text = value;
        }
    }
    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Failed to read password parameters.");
    }
    if (seed.empty() || start_text.empty() || length_text.empty()) {
        throw std::invalid_argument("Missing password parameters.");
    }
    std::uint64_t password_start = parse_number(start_text);
    if (part_two) {
        constexpr std::uint64_t part_two_offset = 100000000000000ULL;
        if (password_start > std::numeric_limits<std::uint64_t>::max() -
                                 part_two_offset) {
            throw std::invalid_argument("Password parameters overflow.");
        }
        password_start += part_two_offset;
    }
    return generate_password(seed, password_start, parse_number(length_text));
}

}

std::string generate_password(std::string_view seed, std::uint64_t password_start,
                              std::uint64_t password_length) {
    if (seed.empty()) {
        throw std::invalid_argument("Seed must not be empty.");
    }
    if (password_start == 0) {
        throw std::invalid_argument("Password start must be 1-based.");
    }
    if (password_length == 0) {
        throw std::invalid_argument("Password length must be positive.");
    }
    const std::uint64_t first_index = password_start - 1;
    if (password_length - 1 >
        std::numeric_limits<std::uint64_t>::max() - first_index) {
        throw std::invalid_argument("Password parameters overflow.");
    }

    std::string password;
    for (std::uint64_t offset = 0; offset < password_length; ++offset) {
        password.push_back(character_at(seed, first_index + offset));
    }
    return password;
}

std::string generate_password_for_document(std::istream& input) {
    return generate_password_for_document(input, false);
}

std::string generate_password_for_document_part_two(std::istream& input) {
    return generate_password_for_document(input, true);
}
