#include "solver.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::string program;
    if (!(std::cin >> program)) {
        throw std::runtime_error("Failed to read the waypoint program.");
    }

    std::string extra_input;
    if (std::cin >> extra_input) {
        throw std::runtime_error("Expected a single waypoint program.");
    }

    std::cout << maximum_rearranged_distance(program) << '\n';
}
