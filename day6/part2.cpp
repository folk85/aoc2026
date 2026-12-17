#include "solver.hpp"

#include <iostream>

int main() {
    const Coordinates result = light_coordinates(
        std::cin, 2026, {47, 30}, {29, 59}, {56, 35});
    std::cout << result.x << ',' << result.y << '\n';
}
