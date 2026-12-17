#include "solver.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

void expect_equal(std::uint64_t actual, std::uint64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected print time.");
    }
}

int main() {
    expect_equal(partially_repaired_print_time(
        "...#..\n"
        "......\n"
        "F...F.\n"
        "L..7..\n"
        "......\n"
        "...#..\n"),
        290521);

    expect_equal(partially_repaired_print_time(
        "F-7\n"
        "|#|\n"
        "L-J\n"),
        50104);

    expect_equal(partially_repaired_print_time(
        "..........\n"
        ".|.F..|...\n"
        "..|....-..\n"
        "...L.F-..J\n"
        "L...#...-.\n"
        ".....-...|\n"
        "..7#L..|..\n"
        "|.........\n"
        "..||..-.-.\n"
        "..........\n"),
        1853455);

    expect_equal(fully_repaired_print_time(
        "...#..\n"
        "......\n"
        "F...F.\n"
        "L..7..\n"
        "......\n"
        "...#..\n"),
        662985);

    expect_equal(fully_repaired_print_time(
        "..........\n"
        ".|.F..|...\n"
        "..|....-..\n"
        "...L.F-..J\n"
        "L...#...-.\n"
        ".....-...|\n"
        "..7#L..|..\n"
        "|.........\n"
        "..||..-.-.\n"
        ".........."),
        2663193);
}
