#include "solver.hpp"

#include <cmath>
#include <istream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

enum class RuleKind {
    absolute,
    offset,
    midpoint
};

struct Rule {
    RuleKind kind;
    Point point;
    std::int64_t dx;
    std::int64_t dy;
    std::string first;
    std::string second;
};

void trim(std::string& text) {
    while (!text.empty() && (text.front() == ' ' || text.front() == '\r')) {
        text.erase(text.begin());
    }
    while (!text.empty() && (text.back() == ' ' || text.back() == '\r')) {
        text.pop_back();
    }
}

std::string left_of(std::string text, std::size_t position) {
    text.erase(position);
    trim(text);
    return text;
}

Point parse_point(const std::string& text) {
    const std::size_t comma = text.find(',');
    if (comma == std::string::npos) {
        throw std::invalid_argument("Invalid coordinate.");
    }
    std::string x_text = text.substr(0, comma);
    std::string y_text = text.substr(comma + 1);
    trim(x_text);
    trim(y_text);

    std::size_t parsed;
    const std::int64_t x = std::stoll(x_text, &parsed);
    if (parsed != x_text.size()) {
        throw std::invalid_argument("Invalid x coordinate.");
    }
    const std::int64_t y = std::stoll(y_text, &parsed);
    if (parsed != y_text.size()) {
        throw std::invalid_argument("Invalid y coordinate.");
    }
    return {x, y};
}

Rule parse_rule(const std::string& line) {
    const std::size_t is_at = line.find(" is at ");
    if (is_at != std::string::npos) {
        return {RuleKind::absolute, parse_point(line.substr(is_at + 7)), 0, 0, {}, {}};
    }

    const std::size_t is_offset = line.find(" is ");
    const std::size_t from = line.find(" from ", is_offset == std::string::npos ? 0 : is_offset);
    if (is_offset != std::string::npos && from != std::string::npos) {
        std::string offset = line.substr(is_offset + 4, from - (is_offset + 4));
        trim(offset);
        if (offset.empty() || (offset.front() != '+' && offset.front() != '-')) {
            throw std::invalid_argument("Invalid offset.");
        }
        const std::size_t comma = offset.find(',');
        if (comma == std::string::npos) {
            throw std::invalid_argument("Invalid offset.");
        }
        std::string dx_text = offset.substr(0, comma);
        std::string dy_text = offset.substr(comma + 1);
        trim(dx_text);
        trim(dy_text);
        std::size_t parsed;
        const std::int64_t dx = std::stoll(dx_text, &parsed);
        if (parsed != dx_text.size()) {
            throw std::invalid_argument("Invalid offset.");
        }
        const std::int64_t dy = std::stoll(dy_text, &parsed);
        if (parsed != dy_text.size()) {
            throw std::invalid_argument("Invalid offset.");
        }
        std::string base = line.substr(from + 6);
        trim(base);
        return {RuleKind::offset, {}, dx, dy, base, {}};
    }

    const std::size_t is_between = line.find(" is between ");
    if (is_between != std::string::npos) {
        std::string pair = line.substr(is_between + 12);
        trim(pair);
        const std::size_t and_position = pair.find(" and ");
        if (and_position == std::string::npos) {
            throw std::invalid_argument("Invalid midpoint instruction.");
        }
        std::string first = pair.substr(0, and_position);
        std::string second = pair.substr(and_position + 5);
        trim(first);
        trim(second);
        return {RuleKind::midpoint, {}, 0, 0, first, second};
    }

    throw std::invalid_argument("Unknown location instruction.");
}

Point midpoint(Point left, Point right) {
    if ((left.x & 1LL) != (right.x & 1LL) || (left.y & 1LL) != (right.y & 1LL)) {
        throw std::invalid_argument("Midpoint coordinates are not integers.");
    }
    return {(left.x + right.x) / 2, (left.y + right.y) / 2};
}

}

Point resolve_location(std::istream& input, std::string_view name) {
    std::unordered_map<std::string, std::vector<Rule>> rules;
    std::string line;
    while (std::getline(input, line)) {
        trim(line);
        if (line.empty()) {
            continue;
        }

        std::size_t name_end = line.find(" is ");
        if (name_end == std::string::npos) {
            throw std::invalid_argument("Invalid location instruction.");
        }
        std::string location_name = left_of(line, name_end);
        rules[location_name].push_back(parse_rule(line));
    }
    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Failed to read location instructions.");
    }

    std::unordered_map<std::string, Point> resolved;
    std::unordered_set<std::string> resolving;

    auto resolve_name = [&](auto&& self, const std::string& location_name) -> Point {
        const auto known = resolved.find(location_name);
        if (known != resolved.end()) {
            return known->second;
        }
        if (resolving.find(location_name) != resolving.end()) {
            throw std::invalid_argument("Circular location instruction.");
        }
        resolving.insert(location_name);

        const auto found = rules.find(location_name);
        if (found == rules.end()) {
            resolving.erase(location_name);
            throw std::invalid_argument("Unknown location: " + location_name);
        }

        bool have_result = false;
        Point result{};
        for (const Rule& rule : found->second) {
            Point candidate;
            if (rule.kind == RuleKind::absolute) {
                candidate = rule.point;
            } else if (rule.kind == RuleKind::offset) {
                Point base = self(self, rule.first);
                candidate = {base.x + rule.dx, base.y + rule.dy};
            } else {
                Point first = self(self, rule.first);
                Point second = self(self, rule.second);
                candidate = midpoint(first, second);
            }

            if (have_result && !(candidate == result)) {
                resolving.erase(location_name);
                throw std::invalid_argument("Conflicting instructions for " + location_name);
            }
            result = candidate;
            have_result = true;
        }

        if (!have_result) {
            resolving.erase(location_name);
            throw std::invalid_argument("No instruction for " + location_name);
        }
        resolving.erase(location_name);
        resolved[location_name] = result;
        return result;
    };

    const std::string target(name);
    try {
        return resolve_name(resolve_name, target);
    } catch (const std::invalid_argument&) {
        std::unordered_map<std::string, std::size_t> indices;
        auto add_name = [&](const std::string& location_name) {
            if (indices.find(location_name) == indices.end()) {
                indices.emplace(location_name, indices.size());
            }
        };
        add_name(target);
        for (const auto& [location_name, location_rules] : rules) {
            add_name(location_name);
            for (const Rule& rule : location_rules) {
                if (rule.kind != RuleKind::absolute) {
                    add_name(rule.first);
                }
                if (rule.kind == RuleKind::midpoint) {
                    add_name(rule.second);
                }
            }
        }

        const std::size_t variable_count = indices.size();
        std::vector<std::vector<long double>> matrix;
        for (const auto& [location_name, location_rules] : rules) {
            const std::size_t location_index = indices.at(location_name);
            for (const Rule& rule : location_rules) {
                std::vector<long double> row(variable_count + 2, 0.0L);
                if (rule.kind == RuleKind::absolute) {
                    row[location_index] = 1.0L;
                    row[variable_count] = static_cast<long double>(rule.point.x);
                    row[variable_count + 1] = static_cast<long double>(rule.point.y);
                } else if (rule.kind == RuleKind::offset) {
                    row[location_index] += 1.0L;
                    row[indices.at(rule.first)] -= 1.0L;
                    row[variable_count] = static_cast<long double>(rule.dx);
                    row[variable_count + 1] = static_cast<long double>(rule.dy);
                } else {
                    row[location_index] += 2.0L;
                    row[indices.at(rule.first)] -= 1.0L;
                    row[indices.at(rule.second)] -= 1.0L;
                }
                matrix.push_back(std::move(row));
            }
        }

        auto solve_coordinate = [&](std::size_t right_hand_side) -> long double {
            std::vector<std::vector<long double>> reduced = matrix;
            std::vector<std::size_t> pivot_rows(variable_count, matrix.size());
            std::size_t next_pivot_row = 0;
            constexpr long double tolerance = 1e-12L;

            for (std::size_t column = 0;
                 column < variable_count && next_pivot_row < reduced.size();
                 ++column) {
                std::size_t best_row = next_pivot_row;
                for (std::size_t row = next_pivot_row + 1; row < reduced.size(); ++row) {
                    if (std::abs(reduced[row][column]) > std::abs(reduced[best_row][column])) {
                        best_row = row;
                    }
                }
                if (std::abs(reduced[best_row][column]) <= tolerance) {
                    continue;
                }

                std::swap(reduced[next_pivot_row], reduced[best_row]);
                const long double pivot = reduced[next_pivot_row][column];
                for (std::size_t item = column; item < reduced[next_pivot_row].size(); ++item) {
                    reduced[next_pivot_row][item] /= pivot;
                }
                for (std::size_t row = 0; row < reduced.size(); ++row) {
                    if (row == next_pivot_row) {
                        continue;
                    }
                    const long double factor = reduced[row][column];
                    if (std::abs(factor) <= tolerance) {
                        continue;
                    }
                    for (std::size_t item = column; item < reduced[row].size(); ++item) {
                        reduced[row][item] -= factor * reduced[next_pivot_row][item];
                    }
                }
                pivot_rows[column] = next_pivot_row;
                ++next_pivot_row;
            }

            for (const auto& row : reduced) {
                bool has_coefficient = false;
                for (std::size_t column = 0; column < variable_count; ++column) {
                    if (std::abs(row[column]) > tolerance) {
                        has_coefficient = true;
                        break;
                    }
                }
                if (!has_coefficient && std::abs(row[right_hand_side]) > tolerance) {
                    throw std::invalid_argument("Conflicting location instructions.");
                }
            }

            const std::size_t target_index = indices.at(target);
            const std::size_t target_row = pivot_rows[target_index];
            if (target_row == matrix.size()) {
                throw std::invalid_argument("Location is underdetermined: " + target);
            }
            for (std::size_t column = 0; column < variable_count; ++column) {
                if (column != target_index && pivot_rows[column] == matrix.size()
                    && std::abs(reduced[target_row][column]) > tolerance) {
                    throw std::invalid_argument("Location is underdetermined: " + target);
                }
            }
            return reduced[target_row][right_hand_side];
        };

        const long double x = solve_coordinate(variable_count);
        const long double y = solve_coordinate(variable_count + 1);
        const long double rounded_x = std::round(x);
        const long double rounded_y = std::round(y);
        constexpr long double int64_limit = 9223372036854775808.0L;
        if (std::abs(x - rounded_x) > 1e-7L || std::abs(y - rounded_y) > 1e-7L
            || rounded_x < -int64_limit || rounded_x >= int64_limit
            || rounded_y < -int64_limit || rounded_y >= int64_limit) {
            throw std::invalid_argument("Location coordinates are not integers.");
        }
        return {static_cast<std::int64_t>(rounded_x), static_cast<std::int64_t>(rounded_y)};
    }
}
