#include "solver.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--part-two") {
        std::cout << fully_repaired_print_time(std::cin) << '\n';
        return 0;
    }
    std::cout << partially_repaired_print_time(std::cin) << '\n';
}
