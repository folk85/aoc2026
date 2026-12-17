#include "solver.hpp"

#include <algorithm>
#include <istream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
struct Instruction {
    bool subtract = false;
    std::int64_t value = 0;
    char condition = 0;
    std::int64_t threshold = 0;
};

struct Interval {
    std::int64_t lo, hi;
};

std::int64_t subtract(std::int64_t a, std::int64_t b) {
    constexpr auto min = std::numeric_limits<std::int64_t>::min();
    constexpr auto max = std::numeric_limits<std::int64_t>::max();
    if ((b > 0 && a < min + b) || (b < 0 && a > max + b))
        throw std::overflow_error("Accumulator overflow.");
    return a - b;
}

void append_intersection(std::vector<Interval>& result, Interval interval,
                         std::int64_t lo, std::int64_t hi) {
    interval.lo = std::max(interval.lo, lo);
    interval.hi = std::min(interval.hi, hi);
    if (interval.lo <= interval.hi) result.push_back(interval);
}
}

std::uint64_t count_warehouse_locations(std::istream& input, std::int64_t item) {
    std::vector<Instruction> program;
    std::string line;
    while (std::getline(input, line)) {
        if (line.empty() || line == "\r") continue;
        std::istringstream parser(line);
        std::string acc, equals, left, op, right;
        if (!(parser >> acc >> equals >> left >> op >> right) ||
            acc != "acc" || equals != "=")
            throw std::invalid_argument("Invalid warehouse instruction.");
        Instruction instruction;
        std::string number;
        if (left == "acc" && op == "+") {
            number = right;
        } else if (op == "-" && right == "acc") {
            instruction.subtract = true;
            number = left;
        } else {
            throw std::invalid_argument("Invalid warehouse operation.");
        }
        std::size_t parsed = 0;
        instruction.value = std::stoll(number, &parsed);
        if (parsed != number.size()) throw std::invalid_argument("Invalid operand.");
        std::string if_word, condition_acc, comparator;
        if (parser >> if_word) {
            if (if_word != "if" ||
                !(parser >> condition_acc >> comparator >> instruction.threshold) ||
                condition_acc != "acc" || (comparator != "<" && comparator != ">"))
                throw std::invalid_argument("Invalid warehouse condition.");
            instruction.condition = comparator[0];
        }
        std::string extra;
        if (parser >> extra) throw std::invalid_argument("Unexpected instruction text.");
        program.push_back(instruction);
    }
    if (input.bad()) throw std::runtime_error("Failed to read warehouse program.");

    constexpr auto min = std::numeric_limits<std::int64_t>::min();
    constexpr auto max = std::numeric_limits<std::int64_t>::max();
    std::vector<Interval> intervals{{item, item}};
    for (auto it = program.rbegin(); it != program.rend(); ++it) {
        const Instruction& instruction = *it;
        std::vector<Interval> previous;
        for (const Interval interval : intervals) {
            if (instruction.condition == '<')
                append_intersection(previous, interval, instruction.threshold, max);
            else if (instruction.condition == '>')
                append_intersection(previous, interval, min, instruction.threshold);
            Interval inverse = instruction.subtract
                ? Interval{subtract(instruction.value, interval.hi),
                           subtract(instruction.value, interval.lo)}
                : Interval{subtract(interval.lo, instruction.value),
                           subtract(interval.hi, instruction.value)};
            if (instruction.condition == '<') {
                if (instruction.threshold != min)
                    append_intersection(previous, inverse, min, instruction.threshold - 1);
            } else if (instruction.condition == '>') {
                if (instruction.threshold != max)
                    append_intersection(previous, inverse, instruction.threshold + 1, max);
            } else {
                previous.push_back(inverse);
            }
        }
        std::sort(previous.begin(), previous.end(),
                  [](Interval a, Interval b) { return a.lo < b.lo; });
        intervals.clear();
        for (Interval interval : previous) {
            if (!intervals.empty() &&
                (interval.lo <= intervals.back().hi ||
                 (intervals.back().hi != max && interval.lo == intervals.back().hi + 1))) {
                intervals.back().hi = std::max(intervals.back().hi, interval.hi);
            } else {
                intervals.push_back(interval);
            }
        }
    }
    std::uint64_t count = 0;
    for (Interval interval : intervals) {
        const std::uint64_t difference = static_cast<std::uint64_t>(interval.hi) -
                                         static_cast<std::uint64_t>(interval.lo);
        if (difference == std::numeric_limits<std::uint64_t>::max() ||
            count > std::numeric_limits<std::uint64_t>::max() - difference - 1)
            throw std::overflow_error("Location count overflow.");
        count += difference + 1;
    }
    return count;
}
