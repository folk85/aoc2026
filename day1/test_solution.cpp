#include "solver.hpp"

#include <sstream>
#include <stdexcept>

void expect_equal(std::int64_t actual, std::int64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected product.");
    }
}

int main() {
    {
        std::istringstream input(
            "57\n57\n55\n57\n76\n78\n57\n45\n43\n78\n43\n76\n43\n78\n"
            "57\n45\n57\n76\n43\n43\n76\n");
        expect_equal(top_three_product(input), 186276);
    }

    {
        std::istringstream input(
            "57\n57\n55\n57\n76\n78\n57\n45\n43\n78\n43\n76\n43\n78\n"
            "57\n45\n57\n76\n43\n43\n76\n");
        expect_equal(least_three_product(input), 193050);
    }

    {
        std::istringstream input("8 8 7 7 3 3 1 1");
        expect_equal(top_three_product(input), 21);
    }

    {
        std::istringstream input("10 10 10 10 10 6 4 2 1");
        expect_equal(least_three_product(input), 8);
    }

    {
        std::istringstream input("4 4 4 9 9 2 2");
        expect_equal(top_three_product(input), 72);
    }

    {
        std::istringstream input("1 1 2 2");
        bool threw = false;
        try {
            (void)top_three_product(input);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        if (!threw) {
            throw std::runtime_error("Expected an invalid_argument.");
        }
    }
}
