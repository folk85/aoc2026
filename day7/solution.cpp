#include "solver.hpp"

#include <iostream>

int main() {
    Point location = resolve_location(std::cin, "X");
    std::cout << location.x << ',' << location.y << '\n';
}
