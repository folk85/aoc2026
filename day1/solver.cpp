#include "solver.hpp"

#include <algorithm>
#include <istream>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

using Frequencies = std::unordered_map<std::int64_t, std::size_t>;

Frequencies count_ids(std::istream& input) {
    std::unordered_map<std::int64_t, std::size_t> frequencies;
    std::int64_t id;
    while (input >> id) {
        ++frequencies[id];
    }

    if (!input.eof()) {
        throw std::runtime_error("Input contains a non-integer ID.");
    }
    return frequencies;
}

std::int64_t product_of_three(std::istream& input, bool most_common) {
    const auto frequencies = count_ids(input);
    if (frequencies.size() < 3) {
        throw std::invalid_argument("At least three distinct IDs are required.");
    }

    std::vector<std::pair<std::int64_t, std::size_t>> ranked(
        frequencies.begin(), frequencies.end());
    std::sort(ranked.begin(), ranked.end(), [most_common](const auto& left, const auto& right) {
        if (left.second != right.second) {
            return most_common ? left.second > right.second : left.second < right.second;
        }
        return left.first < right.first;
    });

    return ranked[0].first * ranked[1].first * ranked[2].first;
}

}

std::int64_t top_three_product(std::istream& input) {
    return product_of_three(input, true);
}

std::int64_t least_three_product(std::istream& input) {
    return product_of_three(input, false);
}
