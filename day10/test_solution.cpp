#include "solver.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

void expect_equal(std::uint64_t actual, std::uint64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected instruction count.");
    }
}

int main() {
    const std::string first =
        "########\n"
        "#@....S#\n"
        "########\n";
    expect_equal(minimum_instructions_for_region(first), 5);
    expect_equal(minimum_broadcast_instructions_for_region(
        "######\n"
        "#@@SS#\n"
        "######\n"), 2);

    const std::string sample =
        "###################\n"
        "#@#...#@....#@....#\n"
        "#.#.#.#.###.#.#####\n"
        "#...#.#.#.#.#.#...#\n"
        "#.#####.#.#.#.#.#.#\n"
        "#....S#...#S#...#S#\n"
        "###################\n"
        "\n"
        "#########################\n"
        "#@..#.#@....#@..#.#@....#\n"
        "#.###.#.#####.#.#.#####.#\n"
        "#.....#.#...#.#.#.#.#...#\n"
        "#####.#.#.###.###.#.#.###\n"
        "#....S#....S#....S#....S#\n"
        "#########################\n"
        "\n"
        "#########################\n"
        "#@..#...#@....#.#@......#\n"
        "#.#.#.#.#.#####.#.#.#####\n"
        "#.#...#.#.#.....#.#.....#\n"
        "#.#######.#.###.#.#####.#\n"
        "#...#...#.#...#.#.#...#.#\n"
        "#.#.#.###.###.#.#.###.#.#\n"
        "#.#....S#.....#S#...#..S#\n"
        "#########################\n";
    expect_equal(
        minimum_broadcast_instructions_for_region(
            "###################\n"
            "#@#...#@....#@....#\n"
            "#.#.#.#.###.#.#####\n"
            "#...#.#.#.#.#.#...#\n"
            "#.#####.#.#.#.#.#.#\n"
            "#....S#...#S#...#S#\n"
            "###################"),
        21);
    expect_equal(
        minimum_broadcast_instructions_for_region(
            "#########################\n"
            "#@..#.#@....#@..#.#@....#\n"
            "#.###.#.#####.#.#.#####.#\n"
            "#.....#.#...#.#.#.#.#...#\n"
            "#####.#.#.###.###.#.#.###\n"
            "#....S#....S#....S#....S#\n"
            "#########################"),
        16);
    expect_equal(
        minimum_broadcast_instructions_for_region(
            "#########################\n"
            "#@..#...#@....#.#@......#\n"
            "#.#.#.#.#.#####.#.#.#####\n"
            "#.#...#.#.#.....#.#.....#\n"
            "#.#######.#.###.#.#####.#\n"
            "#...#...#.#...#.#.#...#.#\n"
            "#.#.#.###.###.#.#.###.#.#\n"
            "#.#....S#.....#S#...#..S#\n"
            "#########################"),
        34);
    std::istringstream sample_input(sample);
    expect_equal(minimum_broadcast_instructions_product(sample_input), 11424);

    std::istringstream part_one_sample_input(sample);
    expect_equal(minimum_instructions_product(part_one_sample_input), 48384);

    std::istringstream complete_input(first);
    expect_equal(minimum_instructions_product(complete_input), 5);
}
