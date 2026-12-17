#include "solver.hpp"

#include <sstream>
#include <stdexcept>

void expect_point(Point actual, Point expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected location.");
    }
}

int main() {
    std::istringstream sample(
        "A is at 10606,13707\n"
        "B is +17,-161 from A\n"
        "C is -91,+60 from D\n"
        "E is at 10379,13888\n"
        "G is +0,-0 from H\n"
        "SHOVEL is between F and C\n"
        "F is at 9960,13817\n"
        "D is between E and B\n");

    expect_point(resolve_location(sample, "SHOVEL"), {10185, 13797});

    std::istringstream offset_only(
        "ROOT is at 10,20\n"
        "NEXT is +3,-4 from ROOT\n");
    expect_point(resolve_location(offset_only, "NEXT"), {13, 16});

    std::istringstream inferred_x(
        "A is at 10,20\n"
        "C is +4,+6 from A\n"
        "M is between C and B\n"
        "M is between B and X\n");
    expect_point(resolve_location(inferred_x, "X"), {14, 26});

    bool threw = false;
    try {
        std::istringstream missing("A is at 1,2\n");
        (void)resolve_location(missing, "SHOVEL");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an unknown location to be rejected.");
    }
}
