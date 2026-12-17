#include "solver.hpp"

#include <cstdint>
#include <sstream>
#include <stdexcept>

void expect_equal(std::uint64_t actual, std::uint64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected reachable-number sum.");
    }
}

int main() {
    std::istringstream sample("[9] [*9] [/2] [1->9] [oct] [bksp]");
    expect_equal(reachable_number_sum(sample), 4268);

    std::istringstream sample_all("[9] [*9] [/2] [1->9] [oct] [bksp]");
    expect_equal(reachable_number_sum_all(sample_all), 35332647);

    std::istringstream append_only("[9]");
    expect_equal(reachable_number_sum(append_only), 1107);

    std::istringstream append_only_all("[9]");
    expect_equal(reachable_number_sum_all(append_only_all), 11106);

    std::istringstream multiply_over_limit("[*10000] [1]");
    expect_equal(reachable_number_sum_all(multiply_over_limit), 1234);

    std::istringstream replace_over_limit("[0->10000] [1]");
    expect_equal(reachable_number_sum_all(replace_over_limit), 1234);

    std::istringstream max_value("[9999]");
    expect_equal(reachable_number_sum_all(max_value), 9999);

    bool threw = false;
    try {
        std::istringstream invalid("[*]");
        (void)reachable_number_sum(invalid);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected malformed button to be rejected.");
    }
}
