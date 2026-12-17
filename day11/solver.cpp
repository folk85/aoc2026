#include "solver.hpp"

#include <cctype>
#include <istream>
#include <sstream>
#include <stdexcept>
#include <string>

std::int64_t execute_warehouse_program(std::istream& input, std::int64_t item) {
    std::int64_t acc = item;
    std::string line;

    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream parse(line);
        std::string acc1, equals, expression;
        parse >> acc1 >> equals;
        if (acc1 != "acc" || equals != "=") {
            throw std::runtime_error("Invalid warehouse instruction.");
        }

        std::string left;
        std::string operator_text;
        std::string right;
        parse >> left >> operator_text >> right;
        if (left == "acc") {
            if (operator_text != "+") {
                throw std::runtime_error("Invalid accumulator addition.");
            }
            std::int64_t value;
            try {
                value = std::stoll(right);
            } catch (const std::exception&) {
                throw std::runtime_error("Invalid accumulator value.");
            }
            bool apply = true;
            std::string if_text, condition_acc, condition_op;
            std::int64_t threshold;
            if (parse >> if_text >> condition_acc >> condition_op >> threshold) {
                if (if_text != "if" || condition_acc != "acc") {
                    throw std::runtime_error("Invalid warehouse condition.");
                }
                if (condition_op == "<") apply = acc < threshold;
                else if (condition_op == ">") apply = acc > threshold;
                else throw std::runtime_error("Invalid warehouse condition.");
            }
            if (apply) acc += value;
        } else {
            std::int64_t value;
            try {
                value = std::stoll(left);
            } catch (const std::exception&) {
                throw std::runtime_error("Invalid subtraction value.");
            }
            if (operator_text != "-") {
                throw std::runtime_error("Invalid accumulator subtraction.");
            }
            if (right != "acc") {
                throw std::runtime_error("Invalid accumulator subtraction operand.");
            }
            bool apply = true;
            std::string if_text, condition_acc, condition_op;
            std::int64_t threshold;
            if (parse >> if_text >> condition_acc >> condition_op >> threshold) {
                if (if_text != "if" || condition_acc != "acc") {
                    throw std::runtime_error("Invalid warehouse condition.");
                }
                if (condition_op == "<") apply = acc < threshold;
                else if (condition_op == ">") apply = acc > threshold;
                else throw std::runtime_error("Invalid warehouse condition.");
            }
            if (apply) acc = value - acc;
        }
    }

    if (!input.eof()) {
        throw std::runtime_error("Failed to read warehouse program.");
    }
    return acc;
}
