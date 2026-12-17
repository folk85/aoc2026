#include "solver.hpp"

#include <sstream>
#include <stdexcept>

void expect_equal(std::int64_t actual, std::int64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected warehouse location.");
    }
}

int main() {
    std::istringstream sample(
        "acc = acc + 48 if acc < 460\n"
        "acc = 1538 - acc\n"
        "acc = 2109 - acc if acc > 1055\n"
        "acc = acc + 513\n"
        "acc = acc + -8 if acc > 1554\n"
        "acc = 3937 - acc\n"
        "acc = 4773 - acc if acc > 2385\n"
        "acc = acc + 1 if acc > 2380\n"
        "acc = 4765 - acc if acc < 2382\n"
        "acc = acc + -1 if acc < 2384\n"
        "acc = 4769 - acc if acc < 2385\n"
        "acc = acc + -359\n");
    expect_equal(execute_warehouse_program(sample, 2026), 3545);
    sample.clear();
    sample.seekg(0);
    expect_equal(static_cast<std::int64_t>(count_warehouse_locations(sample, 2026)), 40);

    std::istringstream arithmetic(
        "acc = acc + 10 if acc < 100\n"
        "acc = 93 - acc\n"
        "acc = acc + -3\n");
    expect_equal(execute_warehouse_program(arithmetic, 90), -10);

    std::istringstream reverse("acc = 1000 - acc\n");
    expect_equal(execute_warehouse_program(reverse, 2026), -1026);

    std::istringstream overlap("acc = acc + 1 if acc < 1\n");
    expect_equal(static_cast<std::int64_t>(count_warehouse_locations(overlap, 1)), 2);
    std::istringstream negative("acc = 5 - acc if acc > 0\n");
    expect_equal(static_cast<std::int64_t>(count_warehouse_locations(negative, -3)), 2);

    const std::string fixture =
        "acc = acc + 3 if acc < 2\n"
        "acc = 5 - acc if acc > -1\n"
        "acc = acc + -2 if acc > 4\n";
    for (std::int64_t target = -10; target <= 10; ++target) {
        std::int64_t expected = 0;
        for (std::int64_t initial = -50; initial <= 50; ++initial) {
            std::istringstream forward(fixture);
            if (execute_warehouse_program(forward, initial) == target) ++expected;
        }
        std::istringstream backward(fixture);
        expect_equal(static_cast<std::int64_t>(
            count_warehouse_locations(backward, target)), expected);
    }
}
