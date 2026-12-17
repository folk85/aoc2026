#include "solver.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

void expect_equal(std::uint64_t actual, std::uint64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected square count.");
    }
}

std::uint64_t count_squares(std::string_view map) {
    std::istringstream input{std::string(map)};
    return count_grid_aligned_squares(input);
}

std::uint64_t count_rotated_squares(std::string_view map) {
    std::istringstream input{std::string(map)};
    return count_squares_any_orientation(input);
}

int main() {
    expect_equal(count_squares("#...#\n.....\n.....\n.....\n#...#\n"), 1);
    expect_equal(count_squares("#..#\n.##.\n.##.\n#..#\n"), 2);
    expect_equal(count_squares("#.#.#\n.....\n#.#.#\n.....\n#.#.#\n"), 5);
    expect_equal(count_squares("#####\n#####\n#####\n#####\n#####\n"), 30);
    expect_equal(count_squares("#..\n...\n..#\n"), 0);

    expect_equal(count_rotated_squares("#...#\n.....\n.....\n.....\n#...#\n"), 1);
    expect_equal(count_rotated_squares(".#...\n....#\n.....\n#....\n...#.\n"), 1);
    expect_equal(count_rotated_squares("..#..\n.....\n#...#\n.....\n..#..\n"), 1);
    expect_equal(
        count_rotated_squares("....#..\n.......\n#......\n.......\n......#\n.......\n..#....\n"),
        1);
    expect_equal(
        count_rotated_squares("#..#..#\n.......\n.......\n#..#..#\n.......\n.......\n#..#..#\n"),
        6);
    expect_equal(
        count_rotated_squares("..#....\n....#..\n.#....#\n...#...\n#....#.\n..#....\n....#..\n"),
        6);
    expect_equal(count_rotated_squares("#.###\n.##.#\n##.##\n.#.#.\n.##.#\n"), 5);
    expect_equal(
        count_rotated_squares("#######\n#######\n#######\n#######\n#######\n#######\n#######\n"),
        196);

    bool threw = false;
    try {
        (void)count_squares("#..\n..\n");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an invalid_argument for a ragged map.");
    }

    threw = false;
    try {
        (void)count_squares("#x\n##\n");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an invalid_argument for an unknown map cell.");
    }
}
