#include "solver.hpp"

#include <stdexcept>

void expect_equal(std::int64_t actual, std::int64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected travel distance.");
    }
}

int main() {
    expect_equal(travel_distance("obbyb"), 16);
    expect_equal(travel_distance("roygbv"), 11);
    expect_equal(travel_distance("vbgyor"), 30);
    expect_equal(travel_distance("vvvvvv"), 35);

    expect_equal(maximum_rearranged_distance("rybryb"), 32);
    expect_equal(maximum_rearranged_distance("vrvbvg"), 33);
    expect_equal(maximum_rearranged_distance("groovyyoyo"), 55);
    expect_equal(maximum_rearranged_distance("roygbvroygbvroygbv"), 103);

    bool threw = false;
    try {
        (void)travel_distance("rox");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an invalid_argument for invalid colors.");
    }

    threw = false;
    try {
        (void)travel_distance("");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an invalid_argument for an empty program.");
    }
}
