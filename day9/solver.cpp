#include "solver.hpp"

#include <array>
#include <bit>
#include <deque>
#include <istream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

enum Direction : unsigned { UP = 1, RIGHT = 2, DOWN = 4, LEFT = 8 };

constexpr unsigned connections(char tile) {
    switch (tile) {
        case '|': return UP | DOWN;
        case '-': return LEFT | RIGHT;
        case 'F': return DOWN | RIGHT;
        case '7': return DOWN | LEFT;
        case 'L': return UP | RIGHT;
        case 'J': return UP | LEFT;
        default: return 0;
    }
}

constexpr unsigned opposite(unsigned direction) {
    switch (direction) {
        case UP: return DOWN;
        case RIGHT: return LEFT;
        case DOWN: return UP;
        case LEFT: return RIGHT;
        default: return 0;
    }
}

std::array<char, 6> shape_names{'|', '-', 'F', '7', 'L', 'J'};
constexpr std::array<unsigned, 6> shape_connections{
    UP | DOWN, LEFT | RIGHT, DOWN | RIGHT,
    DOWN | LEFT, UP | RIGHT, UP | LEFT
};
constexpr std::array<std::pair<int, int>, 4> steps{
    std::pair<int, int>{-1, 0}, {0, 1}, {1, 0}, {0, -1}
};
constexpr std::array<unsigned, 4> directions{UP, RIGHT, DOWN, LEFT};

std::vector<std::string> parse_board(std::string_view board) {
    std::vector<std::string> rows;
    std::size_t begin = 0;
    while (begin < board.size()) {
        std::size_t end = board.find('\n', begin);
        if (end == std::string_view::npos) {
            end = board.size();
        }
        std::string row(board.substr(begin, end - begin));
        if (!row.empty() && row.back() == '\r') {
            row.pop_back();
        }
        if (!row.empty()) {
            rows.push_back(std::move(row));
        }
        begin = end + 1;
    }

    if (rows.empty() || rows.front().empty()) {
        throw std::invalid_argument("The board must not be empty.");
    }
    const std::size_t width = rows.front().size();
    for (const std::string& row : rows) {
        if (row.size() != width) {
            throw std::invalid_argument("Board rows must have equal widths.");
        }
    }
    return rows;
}

bool propagate_domains(std::vector<unsigned char>& domains,
                       std::size_t height, std::size_t width) {
    std::deque<std::size_t> pending;
    std::vector<bool> queued(domains.size(), false);
    for (std::size_t cell = 0; cell < domains.size(); ++cell) {
        if (domains[cell] != 0) {
            pending.push_back(cell);
            queued[cell] = true;
        }
    }

    while (!pending.empty()) {
        const std::size_t cell = pending.front();
        pending.pop_front();
        queued[cell] = false;
        const std::size_t row = cell / width;
        const std::size_t column = cell % width;
        unsigned char& domain = domains[cell];
        unsigned char retained = domain;

        for (std::size_t shape = 0; shape < shape_connections.size(); ++shape) {
            const unsigned char candidate_bit =
                static_cast<unsigned char>(1U << shape);
            if ((domain & candidate_bit) == 0) {
                continue;
            }
            const unsigned mask = shape_connections[shape];
            bool supported = true;
            for (std::size_t side = 0; side < directions.size(); ++side) {
                const int next_row = static_cast<int>(row) + steps[side].first;
                const int next_column =
                    static_cast<int>(column) + steps[side].second;
                const bool connects = (mask & directions[side]) != 0;
                if (next_row < 0 || next_column < 0 ||
                    next_row >= static_cast<int>(height) ||
                    next_column >= static_cast<int>(width)) {
                    if (connects) {
                        supported = false;
                        break;
                    }
                    continue;
                }

                const std::size_t neighbor =
                    static_cast<std::size_t>(next_row) * width +
                    static_cast<std::size_t>(next_column);
                if (domains[neighbor] == 0) {
                    if (connects) {
                        supported = false;
                        break;
                    }
                    continue;
                }

                bool has_support = false;
                for (std::size_t neighbor_shape = 0;
                     neighbor_shape < shape_connections.size();
                     ++neighbor_shape) {
                    if ((domains[neighbor] &
                         static_cast<unsigned char>(1U << neighbor_shape)) == 0) {
                        continue;
                    }
                    const bool neighbor_connects =
                        (shape_connections[neighbor_shape] &
                         opposite(directions[side])) != 0;
                    if (connects == neighbor_connects) {
                        has_support = true;
                        break;
                    }
                }
                if (!has_support) {
                    supported = false;
                    break;
                }
            }
            if (!supported) {
                retained = static_cast<unsigned char>(retained & ~candidate_bit);
            }
        }

        if (retained == 0) {
            return false;
        }
        if (retained == domain) {
            continue;
        }
        domain = retained;
        for (std::size_t side = 0; side < directions.size(); ++side) {
            const int next_row = static_cast<int>(row) + steps[side].first;
            const int next_column =
                static_cast<int>(column) + steps[side].second;
            if (next_row < 0 || next_column < 0 ||
                next_row >= static_cast<int>(height) ||
                next_column >= static_cast<int>(width)) {
                continue;
            }
            const std::size_t neighbor =
                static_cast<std::size_t>(next_row) * width +
                static_cast<std::size_t>(next_column);
            if (domains[neighbor] != 0 && !queued[neighbor]) {
                pending.push_back(neighbor);
                queued[neighbor] = true;
            }
        }
    }
    return true;
}

bool possible_graph_is_connected(const std::vector<unsigned char>& domains,
                                 std::size_t height, std::size_t width,
                                 std::size_t trace_count) {
    std::size_t first = domains.size();
    for (std::size_t cell = 0; cell < domains.size(); ++cell) {
        if (domains[cell] != 0) {
            first = cell;
            break;
        }
    }
    if (first == domains.size()) {
        return false;
    }

    std::vector<bool> visited(domains.size(), false);
    std::vector<std::size_t> pending{first};
    visited[first] = true;
    std::size_t reached = 0;
    while (!pending.empty()) {
        const std::size_t cell = pending.back();
        pending.pop_back();
        ++reached;
        const std::size_t row = cell / width;
        const std::size_t column = cell % width;
        for (std::size_t side = 0; side < directions.size(); ++side) {
            const int next_row = static_cast<int>(row) + steps[side].first;
            const int next_column =
                static_cast<int>(column) + steps[side].second;
            if (next_row < 0 || next_column < 0 ||
                next_row >= static_cast<int>(height) ||
                next_column >= static_cast<int>(width)) {
                continue;
            }
            const std::size_t neighbor =
                static_cast<std::size_t>(next_row) * width +
                static_cast<std::size_t>(next_column);
            if (domains[neighbor] == 0 || visited[neighbor]) {
                continue;
            }
            bool edge_possible = false;
            for (std::size_t shape = 0; shape < shape_connections.size(); ++shape) {
                if ((domains[cell] & static_cast<unsigned char>(1U << shape)) !=
                        0 &&
                    (shape_connections[shape] & directions[side]) != 0) {
                    edge_possible = true;
                    break;
                }
            }
            if (!edge_possible) {
                continue;
            }
            edge_possible = false;
            for (std::size_t shape = 0; shape < shape_connections.size(); ++shape) {
                if ((domains[neighbor] &
                     static_cast<unsigned char>(1U << shape)) != 0 &&
                    (shape_connections[shape] & opposite(directions[side])) !=
                        0) {
                    edge_possible = true;
                    break;
                }
            }
            if (edge_possible) {
                visited[neighbor] = true;
                pending.push_back(neighbor);
            }
        }
    }
    return reached == trace_count;
}

bool solve_loop(std::vector<unsigned char>& domains, std::size_t height,
                std::size_t width, std::size_t trace_count) {
    if (!propagate_domains(domains, height, width) ||
        !possible_graph_is_connected(domains, height, width, trace_count)) {
        return false;
    }

    std::size_t branch_cell = domains.size();
    unsigned smallest_domain = 7;
    for (std::size_t cell = 0; cell < domains.size(); ++cell) {
        if (domains[cell] == 0) {
            continue;
        }
        const unsigned possibilities = std::popcount(
            static_cast<unsigned>(domains[cell]));
        if (possibilities > 1 && possibilities < smallest_domain) {
            branch_cell = cell;
            smallest_domain = possibilities;
        }
    }
    if (branch_cell == domains.size()) {
        return true;
    }

    const unsigned char choices = domains[branch_cell];
    for (std::size_t shape = 0; shape < shape_connections.size(); ++shape) {
        const unsigned char candidate =
            static_cast<unsigned char>(1U << shape);
        if ((choices & candidate) == 0) {
            continue;
        }
        std::vector<unsigned char> branch = domains;
        branch[branch_cell] = candidate;
        if (solve_loop(branch, height, width, trace_count)) {
            domains = std::move(branch);
            return true;
        }
    }
    return false;
}

} // namespace

std::uint64_t partially_repaired_print_time(std::string_view board) {
    std::vector<std::string> rows = parse_board(board);
    const std::size_t width = rows.front().size();
    for (const std::string& row : rows) {
        if (row.size() != width) {
            throw std::invalid_argument("Board rows must have equal widths.");
        }
    }

    bool changed = true;
    while (changed) {
        changed = false;
        for (std::size_t r = 0; r < rows.size(); ++r) {
            for (std::size_t c = 0; c < width; ++c) {
                if (rows[r][c] != '.') {
                    continue;
                }

                unsigned required = 0;
                unsigned forbidden = 0;
                const std::array<std::pair<int, int>, 4> steps{
                    std::pair<int, int>{-1, 0},
                    {0, 1},
                    {1, 0},
                    {0, -1}
                };
                const std::array<unsigned, 4> directions{UP, RIGHT, DOWN, LEFT};

                for (std::size_t i = 0; i < steps.size(); ++i) {
                    const int nr = static_cast<int>(r) + steps[i].first;
                    const int nc = static_cast<int>(c) + steps[i].second;
                    if (nr < 0 || nc < 0 ||
                        nr >= static_cast<int>(rows.size()) ||
                        nc >= static_cast<int>(width)) {
                        forbidden |= directions[i];
                        continue;
                    }
                    const char neighbor = rows[static_cast<std::size_t>(nr)]
                                            [static_cast<std::size_t>(nc)];
                    if (neighbor == '#') {
                        forbidden |= directions[i];
                    } else if (neighbor != '.') {
                        if (connections(neighbor) & opposite(directions[i])) {
                            required |= directions[i];
                        } else {
                            forbidden |= directions[i];
                        }
                    }
                }

                char unique = '\0';
                unsigned matches = 0;
                for (char shape : shape_names) {
                    const unsigned candidate = connections(shape);
                    if ((candidate & required) == required &&
                        (candidate & forbidden) == 0) {
                        unique = shape;
                        ++matches;
                    }
                }
                if (matches == 1) {
                    rows[r][c] = unique;
                    changed = true;
                }
            }
        }
    }

    std::uint64_t total = 0;
    for (std::size_t r = 0; r < rows.size(); ++r) {
        for (std::size_t c = 0; c < width; ++c) {
            const char tile = rows[r][c];
            std::uint64_t base = 0;
            switch (tile) {
                case '|': base = 2; break;
                case '-': base = 3; break;
                case 'F': base = 5; break;
                case '7': base = 7; break;
                case 'L': base = 11; break;
                case 'J': base = 13; break;
                default: continue;
            }
            const std::uint64_t factor =
                1 + r + 1000 * c;
            total += base * factor;
        }
    }
    return total;
}

std::uint64_t fully_repaired_print_time(std::string_view board) {
    const std::vector<std::string> rows = parse_board(board);
    const std::size_t height = rows.size();
    const std::size_t width = rows.front().size();
    std::vector<unsigned char> domains(height * width, 0);
    std::size_t trace_count = 0;
    for (std::size_t row = 0; row < height; ++row) {
        for (std::size_t column = 0; column < width; ++column) {
            const char tile = rows[row][column];
            const std::size_t cell = row * width + column;
            if (tile == '#') {
                continue;
            }
            ++trace_count;
            if (tile == '.') {
                domains[cell] = 0x3f;
                continue;
            }
            bool recognized = false;
            for (std::size_t shape = 0; shape < shape_names.size(); ++shape) {
                if (tile == shape_names[shape]) {
                    domains[cell] = static_cast<unsigned char>(1U << shape);
                    recognized = true;
                    break;
                }
            }
            if (!recognized) {
                throw std::invalid_argument("The board contains an unknown tile.");
            }
        }
    }
    if (trace_count == 0) {
        throw std::invalid_argument("The board must contain a trace.");
    }
    if (!solve_loop(domains, height, width, trace_count)) {
        throw std::invalid_argument("The board has no single-loop repair.");
    }

    std::uint64_t total = 0;
    for (std::size_t cell = 0; cell < domains.size(); ++cell) {
        if (domains[cell] == 0) {
            continue;
        }
        const std::size_t row = cell / width;
        const std::size_t column = cell % width;
        const std::size_t shape =
            static_cast<std::size_t>(std::countr_zero(
                static_cast<unsigned>(domains[cell])));
        const std::uint64_t base = shape == 0 ? 2 : shape == 1 ? 3 :
            shape == 2 ? 5 : shape == 3 ? 7 : shape == 4 ? 11 : 13;
        total += base * (1 + row + 1000 * column);
    }
    return total;
}

std::uint64_t partially_repaired_print_time(std::istream& input) {
    std::string board;
    std::string line;
    while (std::getline(input, line)) {
        if (!board.empty()) {
            board.push_back('\n');
        }
        board += line;
    }
    if (input.bad()) {
        throw std::runtime_error("Failed to read the board.");
    }
    return partially_repaired_print_time(board);
}

std::uint64_t fully_repaired_print_time(std::istream& input) {
    std::string board;
    std::string line;
    while (std::getline(input, line)) {
        if (!board.empty()) {
            board.push_back('\n');
        }
        board += line;
    }
    if (input.bad()) {
        throw std::runtime_error("Failed to read the board.");
    }
    return fully_repaired_print_time(board);
}
