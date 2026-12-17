#include "solver.hpp"

#include <algorithm>
#include <istream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

std::vector<std::string> read_map(std::istream& input) {
    std::vector<std::string> grid;
    std::string row;
    std::size_t width = 0;
    while (std::getline(input, row)) {
        if (!row.empty() && row.back() == '\r') {
            row.pop_back();
        }
        if (row.empty()) {
            throw std::invalid_argument("Map rows must not be empty.");
        }
        if (grid.empty()) {
            width = row.size();
        } else if (row.size() != width) {
            throw std::invalid_argument("Map rows must have equal lengths.");
        }

        for (const char cell : row) {
            if (cell != '#' && cell != '.') {
                throw std::invalid_argument("Map contains an unknown cell.");
            }
        }
        grid.push_back(std::move(row));
    }

    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Failed to read the map.");
    }
    if (grid.empty()) {
        throw std::invalid_argument("Map must not be empty.");
    }
    return grid;
}

}

std::uint64_t count_grid_aligned_squares(std::istream& input) {
    const std::vector<std::string> grid = read_map(input);
    const std::size_t row_count = grid.size();
    const std::size_t column_count = grid.front().size();
    std::uint64_t square_count = 0;

    for (std::size_t row = 0; row < row_count; ++row) {
        for (std::size_t column = 0; column < column_count; ++column) {
            if (grid[row][column] != '#') {
                continue;
            }

            const std::size_t max_side =
                std::min(row_count - row - 1, column_count - column - 1);
            for (std::size_t side = 1; side <= max_side; ++side) {
                if (grid[row][column + side] == '#' &&
                    grid[row + side][column] == '#' &&
                    grid[row + side][column + side] == '#') {
                    ++square_count;
                }
            }
        }
    }

    return square_count;
}

std::uint64_t count_squares_any_orientation(std::istream& input) {
    const std::vector<std::string> grid = read_map(input);
    const std::int64_t row_count = static_cast<std::int64_t>(grid.size());
    const std::int64_t column_count = static_cast<std::int64_t>(grid.front().size());

    std::vector<std::pair<std::int64_t, std::int64_t>> trees;
    for (std::size_t row = 0; row < grid.size(); ++row) {
        for (std::size_t column = 0; column < grid[row].size(); ++column) {
            if (grid[row][column] == '#') {
                trees.emplace_back(static_cast<std::int64_t>(row),
                                   static_cast<std::int64_t>(column));
            }
        }
    }

    const auto contains_tree = [&grid, row_count, column_count](std::int64_t row,
                                                                 std::int64_t column) {
        return row >= 0 && row < row_count && column >= 0 && column < column_count &&
               grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] == '#';
    };

    std::uint64_t diagonal_square_count = 0;
    for (std::size_t first = 0; first < trees.size(); ++first) {
        const auto [row1, column1] = trees[first];
        for (std::size_t second = first + 1; second < trees.size(); ++second) {
            const auto [row2, column2] = trees[second];
            const std::int64_t row_sum = row1 + row2;
            const std::int64_t column_sum = column1 + column2;
            const std::int64_t row_difference = row2 - row1;
            const std::int64_t column_difference = column2 - column1;

            const std::int64_t first_row_numerator = row_sum - column_difference;
            const std::int64_t first_column_numerator = column_sum + row_difference;
            if (first_row_numerator % 2 != 0 || first_column_numerator % 2 != 0) {
                continue;
            }

            const std::int64_t first_row = first_row_numerator / 2;
            const std::int64_t first_column = first_column_numerator / 2;
            const std::int64_t second_row = (row_sum + column_difference) / 2;
            const std::int64_t second_column = (column_sum - row_difference) / 2;
            if (contains_tree(first_row, first_column) &&
                contains_tree(second_row, second_column)) {
                ++diagonal_square_count;
            }
        }
    }

    return diagonal_square_count / 2;
}
