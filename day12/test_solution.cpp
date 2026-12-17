#include "solver.hpp"

#include <sstream>
#include <stdexcept>

void expect_equal(std::uint64_t actual, std::uint64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected workshop shortest path.");
    }
}

int main() {
    std::istringstream sample(
        "Room \"T\":\n"
        "92tt9\n"
        "2929t\n"
        "TTt2T\n"
        "ttt29\n"
        "99t9t\n"
        "\n"
        "##.##\n"
        "##..#\n"
        "..#..\n"
        "#...#\n"
        "##.##\n"
        "\n"
        "Room \"t\":\n"
        "t9tt9\n"
        "9t2tt\n"
        "t9t9t\n"
        "tt22t\n"
        "9tt29\n"
        "\n"
        "##.##\n"
        "##..#\n"
        "..#..\n"
        "#..##\n"
        "##.##\n"
        "\n"
        "Room \"9\":\n"
        "92229\n"
        "ttt9t\n"
        "t2ttt\n"
        "t9t29\n"
        "9tt9t\n"
        "\n"
        "##.##\n"
        "###.#\n"
        "..#..\n"
        "#.###\n"
        "##.##\n"
        "\n"
        "Room \"2\":\n"
        "92299\n"
        "222t2\n"
        "222t2\n"
        "9t222\n"
        "29229\n"
        "\n"
        "##.##\n"
        "#..##\n"
        "..#..\n"
        "##..#\n"
        "##.##\n");
    expect_equal(minimum_workshop_steps(sample, 0), 40);
    sample.clear();
    sample.seekg(0);
    expect_equal(minimum_workshop_steps(sample, 8), 19472200);

    const std::string crossing =
        "Room \"T\":\n"
        "TTT\nTTT\nTTT\n\n"
        "#.#\n...\n#.#\n";
    for (std::uint64_t expansion = 0, width = 9; expansion < 3;
         ++expansion, width *= 3) {
        std::istringstream input(crossing);
        expect_equal(minimum_workshop_steps(input, expansion), width - 1);
    }
}
