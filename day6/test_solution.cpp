#include "solver.hpp"

#include <cstdint>
#include <sstream>
#include <stdexcept>

void expect_equal(std::uint64_t actual, std::uint64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected middle light ID.");
    }
}

int main() {
    std::istringstream sample(
        "7-8\n"
        "6-9,8\n"
        "1-4,6\n"
        "5-7,6,2\n"
        "9-2,4\n"
        "3-1\n"
        "8-3\n");
    expect_equal(middle_light_id(sample), 6);

    std::istringstream oriented_sample(
        "7-8\n"
        "6-9,8\n"
        "1-4,6\n"
        "5-7,6,2\n"
        "9-2,4\n"
        "3-1\n"
        "8-3\n");
    const Coordinates id7 =
        light_coordinates(oriented_sample, 7, {11, 20}, {10, 22}, {12, 20});
    if (id7.x != 12 || id7.y != 22) {
        throw std::runtime_error("Unexpected coordinates for light 7.");
    }

    bool threw = false;
    try {
        std::istringstream invalid("1-");
        (void)middle_light_id(invalid);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected malformed connection to be rejected.");
    }

    threw = false;
    try {
        std::istringstream inconsistent_anchors(
            "7-8\n"
            "6-9,8\n"
            "1-4,6\n"
            "5-7,6,2\n"
            "9-2,4\n"
            "3-1\n"
            "8-3\n");
        (void)light_coordinates(
            inconsistent_anchors, 7, {11, 20}, {10, 23}, {12, 20});
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected inconsistent anchors to be rejected.");
    }
}
