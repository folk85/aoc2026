#include "solver.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

void expect_password(const std::string& actual, const std::string& expected) {
    if (actual != expected) {
        throw std::runtime_error("Unexpected password.");
    }
}

int main() {
    expect_password(generate_password("abcde", 60, 8), "dceacbed");
    expect_password(generate_password("abcde", 100000000000060, 8), "edebcaac");
    expect_password(generate_password("abc", 1, 3), "abc");
    expect_password(generate_password("x", 1, 1), "x");
    expect_password(generate_password("xy", 4, 2), "xy");

    bool threw = false;
    try {
        (void)generate_password("", 1, 1);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an empty seed to be rejected.");
    }

    threw = false;
    try {
        (void)generate_password("x", 1, 3);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        throw std::runtime_error("Expected an unextendable seed to be rejected.");
    }

    std::istringstream part_one_document(
        "Seed: abcde\nPassword start: 60\nPassword length: 8\n");
    expect_password(generate_password_for_document(part_one_document), "dceacbed");

    std::istringstream part_two_document(
        "Seed: abcde\nPassword start: 60\nPassword length: 8\n");
    expect_password(generate_password_for_document_part_two(part_two_document),
                    "edebcaac");
}
