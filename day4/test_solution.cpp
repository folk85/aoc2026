#include "solver.hpp"

#include <sstream>
#include <stdexcept>
#include <string_view>

void expect_equal(std::uint64_t actual, std::uint64_t expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected instruction count.");
    }
}

int main() {
    expect_equal(minimum_instructions("rgbrgbrgbr"), 3);
    expect_equal(minimum_instructions("?rv"), 2);
    expect_equal(minimum_instructions("o??v???y"), 5);
    expect_equal(minimum_instructions("??bg?v??"), 4);
    expect_equal(minimum_instructions("??b?????"), 1);
    expect_equal(minimum_instructions("???"), 1);
    expect_equal(minimum_instructions("r?g"), 3);

    std::istringstream sample(
        "rgbrgbrgbr\n"
        "?rv\n"
        "o??v???y\n"
        "??bg?v??\n"
        "??b?????\n"
        "???\n");
    expect_equal(total_minimum_instructions(sample), 16);

    std::istringstream joined_sample(
        "rro??\n"
        "?g\n"
        "?g???\n"
        "??r?????\n"
        "??g?\n"
        "??\n"
        "yy?v?o\n"
        "???v\n"
        "b?g??\n"
        "?y??v?or\n"
        "????r?o\n"
        "??\n"
        "?????\n"
        "?r??v?r\n");
    expect_equal(minimum_instructions_for_document(joined_sample), 16);

    bool threw = false;
    try {
        (void)minimum_instructions("rx");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected invalid barcode characters to be rejected.");
    }

    threw = false;
    try {
        (void)minimum_instructions("");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an empty barcode to be rejected.");
    }
}
