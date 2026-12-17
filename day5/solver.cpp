#include "solver.hpp"

#include <cctype>
#include <charconv>
#include <limits>
#include <stdexcept>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

enum class ButtonKind { Append, Multiply, Divide, Replace, Octal, Backspace };

struct Button {
    ButtonKind kind;
    std::uint64_t first = 0;
    std::uint64_t second = 0;
};

std::uint64_t parse_number(const std::string& text) {
    std::uint64_t value = 0;
    if (text.empty()) {
        throw std::invalid_argument("A button number must not be empty.");
    }
    const char* begin = text.data();
    const char* end = begin + text.size();
    const auto result = std::from_chars(begin, end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("A button contains an invalid number.");
    }
    return value;
}

Button parse_button(const std::string& token) {
    if (token.size() < 3 || token.front() != '[' || token.back() != ']') {
        throw std::invalid_argument("Malformed button.");
    }
    const std::string text = token.substr(1, token.size() - 2);

    if (text == "oct") {
        return {ButtonKind::Octal};
    }
    if (text == "bksp") {
        return {ButtonKind::Backspace};
    }
    if (text.front() == '*') {
        return {ButtonKind::Multiply, parse_number(text.substr(1))};
    }
    if (text.front() == '/') {
        const std::uint64_t divisor = parse_number(text.substr(1));
        if (divisor == 0) {
            throw std::invalid_argument("Division by zero.");
        }
        return {ButtonKind::Divide, divisor};
    }
    const std::size_t arrow = text.find("->");
    if (arrow != std::string::npos) {
        if (arrow == 0 || arrow + 2 == text.size()) {
            throw std::invalid_argument("Malformed replacement button.");
        }
        return {
            ButtonKind::Replace,
            parse_number(text.substr(0, arrow)),
            parse_number(text.substr(arrow + 2))};
    }
    return {ButtonKind::Append, parse_number(text)};
}

std::string replace_all(std::string text, std::uint64_t from, std::uint64_t to) {
    const std::string needle = std::to_string(from);
    const std::string replacement = std::to_string(to);
    std::string result;
    std::size_t position = 0;
    while (position < text.size()) {
        const std::size_t found = text.find(needle, position);
        if (found == std::string::npos) {
            result.append(text, position, std::string::npos);
            break;
        }
        result.append(text, position, found - position);
        result += replacement;
        position = found + needle.size();
    }
    if (text.empty()) {
        result = text;
    }
    return result;
}

std::uint64_t append_value(std::uint64_t value, std::uint64_t digit) {
    const std::string digits = std::to_string(digit);
    std::uint64_t factor = 1;
    for (std::size_t i = 0; i < digits.size(); ++i) {
        if (factor > std::numeric_limits<std::uint64_t>::max() / 10) {
            throw std::overflow_error("Button value is too large.");
        }
        factor *= 10;
    }
    if (value > (std::numeric_limits<std::uint64_t>::max() - digit) / factor) {
        throw std::overflow_error("Button value is too large.");
    }
    return value == 0 ? digit : value * factor + digit;
}

std::uint64_t press(std::uint64_t value, const Button& button) {
    switch (button.kind) {
        case ButtonKind::Append:
            return append_value(value, button.first);
        case ButtonKind::Multiply:
            if (value != 0 && button.first >
                std::numeric_limits<std::uint64_t>::max() / value) {
                throw std::overflow_error("Button value is too large.");
            }
            return value * button.first;
        case ButtonKind::Divide:
            return value / button.first;
        case ButtonKind::Replace: {
            const std::string replaced =
                replace_all(std::to_string(value), button.first, button.second);
            return parse_number(replaced);
        }
        case ButtonKind::Octal: {
            std::ostringstream output;
            output << std::oct << value;
            return parse_number(output.str());
        }
        case ButtonKind::Backspace: {
            if (value < 10) {
                return 0;
            }
            return value / 10;
        }
    }
    throw std::logic_error("Unknown button kind.");
}

std::vector<Button> parse_buttons(std::istream& input) {
    std::string document;
    char character;
    while (input.get(character)) {
        if (!std::isspace(static_cast<unsigned char>(character))) {
            document.push_back(character);
        }
    }
    if (input.bad()) {
        throw std::runtime_error("Failed to read the microwave input.");
    }

    std::vector<Button> buttons;
    std::size_t position = 0;
    while (position < document.size()) {
        if (document[position] != '[') {
            throw std::invalid_argument("Malformed button document.");
        }
        const std::size_t end = document.find(']', position);
        if (end == std::string::npos) {
            throw std::invalid_argument("Malformed button document.");
        }
        buttons.push_back(parse_button(document.substr(position, end - position + 1)));
        position = end + 1;
    }
    if (buttons.empty()) {
        throw std::invalid_argument("At least one button is required.");
    }
    return buttons;
}

constexpr std::uint64_t maximum_screen_value = 9999;

bool parse_screen_value(const std::string& text, std::uint64_t& value) {
    value = 0;
    for (const char digit_character : text) {
        if (digit_character < '0' || digit_character > '9') {
            throw std::logic_error("Button produced a non-decimal screen value.");
        }
        const std::uint64_t digit =
            static_cast<std::uint64_t>(digit_character - '0');
        if (value > (maximum_screen_value - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    return true;
}

std::uint64_t press_with_screen_limit(std::uint64_t value, const Button& button) {
    switch (button.kind) {
        case ButtonKind::Append: {
            if (button.first > maximum_screen_value) {
                return value;
            }
            if (value == 0) {
                return button.first;
            }
            std::uint64_t factor = 1;
            for (std::size_t i = 0; i < std::to_string(button.first).size(); ++i) {
                factor *= 10;
            }
            if (value > (maximum_screen_value - button.first) / factor) {
                return value;
            }
            return value * factor + button.first;
        }
        case ButtonKind::Multiply:
            if (value == 0) {
                return 0;
            }
            if (button.first > maximum_screen_value / value) {
                return value;
            }
            return value * button.first;
        case ButtonKind::Divide:
            return value / button.first;
        case ButtonKind::Replace: {
            const std::string replaced =
                replace_all(std::to_string(value), button.first, button.second);
            std::uint64_t result = 0;
            return parse_screen_value(replaced, result) ? result : value;
        }
        case ButtonKind::Octal: {
            std::ostringstream output;
            output << std::oct << value;
            std::uint64_t result = 0;
            return parse_screen_value(output.str(), result) ? result : value;
        }
        case ButtonKind::Backspace:
            return value < 10 ? 0 : value / 10;
    }
    throw std::logic_error("Unknown button kind.");
}

}

std::uint64_t reachable_number_sum(std::istream& input) {
    const std::vector<Button> buttons = parse_buttons(input);

    std::unordered_set<std::uint64_t> reachable{0};
    std::unordered_set<std::uint64_t> frontier{0};
    for (std::size_t depth = 0; depth < 3; ++depth) {
        std::unordered_set<std::uint64_t> next;
        for (const std::uint64_t value : frontier) {
            for (const Button& button : buttons) {
                const std::uint64_t result = press(value, button);
                if (reachable.insert(result).second) {
                    next.insert(result);
                }
            }
        }
        frontier = std::move(next);
    }

    std::uint64_t sum = 0;
    for (const std::uint64_t value : reachable) {
        if (sum > std::numeric_limits<std::uint64_t>::max() - value) {
            throw std::overflow_error("Reachable-number sum is too large.");
        }
        sum += value;
    }
    return sum;
}

std::uint64_t reachable_number_sum_all(std::istream& input) {
    const std::vector<Button> buttons = parse_buttons(input);

    std::vector<bool> reachable(maximum_screen_value + 1, false);
    std::vector<std::uint64_t> frontier{0};
    reachable[0] = true;
    std::uint64_t sum = 0;

    while (!frontier.empty()) {
        std::vector<std::uint64_t> next;
        for (const std::uint64_t value : frontier) {
            for (const Button& button : buttons) {
                const std::uint64_t result = press_with_screen_limit(value, button);
                if (!reachable[static_cast<std::size_t>(result)]) {
                    reachable[static_cast<std::size_t>(result)] = true;
                    sum += result;
                    next.push_back(result);
                }
            }
        }
        frontier = std::move(next);
    }
    return sum;
}
