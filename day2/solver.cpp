#include "solver.hpp"

#include <array>
#include <stdexcept>

namespace {

constexpr std::string_view colors = "roygbv";

std::size_t color_index(char color) {
    const std::size_t index = colors.find(color);
    if (index == std::string_view::npos) {
        throw std::invalid_argument("Program contains an unknown color.");
    }
    return index;
}

std::size_t forward_distance(std::size_t current, std::size_t target) {
    const std::size_t distance = (target + colors.size() - current) % colors.size();
    return distance == 0 ? colors.size() : distance;
}

}

std::int64_t travel_distance(std::string_view program) {
    if (program.empty()) {
        throw std::invalid_argument("The program must not be empty.");
    }

    std::size_t current = 0;
    std::int64_t total_distance = 0;
    for (const char instruction : program) {
        const std::size_t target = color_index(instruction);
        total_distance += static_cast<std::int64_t>(forward_distance(current, target));
        current = target;
    }

    return total_distance;
}

std::int64_t maximum_rearranged_distance(std::string_view program) {
    if (program.empty()) {
        throw std::invalid_argument("The program must not be empty.");
    }

    std::array<std::size_t, colors.size()> remaining{};
    for (const char instruction : program) {
        ++remaining[color_index(instruction)];
    }

    std::size_t current = 0;
    std::int64_t total_distance = 0;
    for (std::size_t used = 0; used < program.size(); ++used) {
        std::size_t best_target = 0;
        std::size_t best_distance = 0;
        for (std::size_t target = 0; target < remaining.size(); ++target) {
            if (remaining[target] == 0) {
                continue;
            }

            const std::size_t distance = forward_distance(current, target);
            if (distance > best_distance) {
                best_distance = distance;
                best_target = target;
            }
        }

        --remaining[best_target];
        total_distance += static_cast<std::int64_t>(best_distance);
        current = best_target;
    }

    return total_distance;
}
