#include "solver.hpp"

#include <algorithm>
#include <array>
#include <istream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

struct Room {
    std::vector<std::string> recursive;
    std::vector<std::string> mundane;
};

using Rooms = std::unordered_map<char, Room>;

Rooms parse_rooms(std::istream& input) {
    Rooms rooms;
    std::string line;
    auto normalize = [](std::string& value) {
        if (!value.empty() && value.back() == '\r') value.pop_back();
    };
    while (std::getline(input, line)) {
        normalize(line);
        if (line.rfind("Room \"", 0) != 0) {
            continue;
        }
        if (line.size() < 8 || line[6] == ' ' ) {
            throw std::runtime_error("Invalid room definition.");
        }
        char name = line[6];
        Room room;
        while (std::getline(input, line)) {
            normalize(line);
            if (!line.empty()) break;
        }
        do {
            room.recursive.push_back(line);
        } while (std::getline(input, line) &&
                 !(normalize(line), line.empty()));
        while (std::getline(input, line)) {
            normalize(line);
            if (!line.empty()) break;
        }
        do {
            room.mundane.push_back(line);
        } while (std::getline(input, line) &&
                 !(normalize(line), line.empty()));
        if (room.recursive.empty()) {
            throw std::runtime_error(std::string("Incomplete recursive room: ") + name);
        }
        if (room.mundane.empty()) throw std::runtime_error("Incomplete mundane room.");
        if (room.recursive.size() != room.mundane.size()) {
            throw std::runtime_error("Room diagrams have inconsistent sizes.");
        }
        for (const std::string& row : room.recursive) {
            if (row.size() != room.recursive.size()) {
                throw std::runtime_error("Recursive room template is not square.");
            }
        }
        for (const std::string& row : room.mundane) {
            if (row.size() != room.mundane.size()) {
                throw std::runtime_error("Mundane room is not square.");
            }
        }
        rooms.emplace(name, std::move(room));
    }
    if (rooms.empty()) {
        throw std::runtime_error("No room definitions found.");
    }
    return rooms;
}

std::uint64_t ipow(std::uint64_t base, std::uint64_t exponent) {
    std::uint64_t result = 1;
    while (exponent--) {
        if (result > (std::numeric_limits<std::uint64_t>::max() / base)) {
            throw std::overflow_error("Workshop dimensions overflow.");
        }
        result *= base;
    }
    return result;
}

struct LeafNode {
    std::uint64_t row;
    std::uint64_t col;
    unsigned side;
};

struct NodeHash {
    std::size_t operator()(const LeafNode& node) const noexcept {
        std::size_t h = static_cast<std::size_t>(node.row);
        h ^= static_cast<std::size_t>(node.col) + 0x9e3779b9U + (h << 6) + (h >> 2);
        h ^= static_cast<std::size_t>(node.side) + 0x9e3779b9U + (h << 6) + (h >> 2);
        return h;
    }
};

bool operator==(const LeafNode& left, const LeafNode& right) noexcept {
    return left.row == right.row && left.col == right.col && left.side == right.side;
}

}

#include "contracted.hpp"

std::uint64_t minimum_workshop_steps(std::istream& input,
                                    std::uint64_t recursive_expansions) {
    return contracted_workshop_steps(parse_rooms(input), recursive_expansions);
}

std::uint64_t legacy_workshop_steps(std::istream& input,
                                      std::uint64_t recursive_expansions) {
    Rooms rooms = parse_rooms(input);

    std::size_t n = rooms.begin()->second.recursive.size();
    // The actual input has 19x19 diagrams; sample and tests use 5x5 diagrams.
    for (const auto& entry : rooms) {
        if (entry.second.recursive.size() != n ||
            entry.second.mundane.size() != n) {
            throw std::runtime_error("Room diagrams have inconsistent sizes.");
        }
    }

    const std::uint64_t room_levels = recursive_expansions + 1;
    const std::uint64_t leaf_count = ipow(static_cast<std::uint64_t>(n), room_levels);
    const std::uint64_t final_width = leaf_count * n;

    struct LeafInfo {
        std::array<int, 4> door{-1, -1, -1, -1};
        std::array<std::array<std::uint64_t, 4>, 4> distance{};
    };
    std::unordered_map<char, LeafInfo> leaf_info;

    const std::array<std::pair<int, int>, 4> directions{{
        {-1, 0}, {0, 1}, {1, 0}, {0, -1}
    }};

    for (const auto& entry : rooms) {
        const Room& room = entry.second;
        LeafInfo info;
        std::array<std::uint64_t, 4> invalid{};
        for (std::size_t i = 0; i < 4; ++i) {
            invalid[i] = std::numeric_limits<std::uint64_t>::max();
        }
        for (std::size_t i = 0; i < 4; ++i) {
            for (std::size_t j = 0; j < 4; ++j) {
                info.distance[i][j] = invalid[i];
            }
        }

        // Directly determine the unique floor cell on each outer wall.
        std::array<std::pair<int, int>, 4> wall_door{{{-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}}};
        for (std::size_t y = 0; y < n; ++y) {
            if (room.mundane[y][0] == '.') wall_door[3] = {static_cast<int>(y), 0};
        }
        for (std::size_t x = 0; x < n; ++x) {
            if (room.mundane[0][x] == '.') wall_door[0] = {0, static_cast<int>(x)};
        }
        for (std::size_t y = 0; y < n; ++y) {
            if (room.mundane[y][n - 1] == '.') wall_door[1] = {static_cast<int>(y), static_cast<int>(n - 1)};
        }
        for (std::size_t x = 0; x < n; ++x) {
            if (room.mundane[n - 1][x] == '.') wall_door[2] = {static_cast<int>(n - 1), static_cast<int>(x)};
        }

        for (unsigned side = 0; side < 4; ++side) {
            const auto [start_y, start_x] = wall_door[side];
            if (start_y < 0) continue;
            info.door[side] = 0;
            std::vector<std::uint64_t> dist(n * n, std::numeric_limits<std::uint64_t>::max());
            std::queue<std::pair<int, int>> bfs;
            bfs.push({start_y, start_x});
            dist[static_cast<std::size_t>(start_y) * n + static_cast<std::size_t>(start_x)] = 0;
            while (!bfs.empty()) {
                const auto [y, x] = bfs.front();
                bfs.pop();
                std::uint64_t current = dist[static_cast<std::size_t>(y) * n + static_cast<std::size_t>(x)];
                for (const auto& [dy, dx] : directions) {
                    int ny = y + dy;
                    int nx = x + dx;
                    if (ny < 0 || nx < 0 ||
                        ny >= static_cast<int>(n) || nx >= static_cast<int>(n)) continue;
                    if (room.mundane[static_cast<std::size_t>(ny)][static_cast<std::size_t>(nx)] == '#') continue;
                    std::size_t index = static_cast<std::size_t>(ny) * n + static_cast<std::size_t>(nx);
                    if (dist[index] != std::numeric_limits<std::uint64_t>::max()) continue;
                    dist[index] = current + 1;
                    bfs.push({ny, nx});
                }
            }
            for (unsigned target = 0; target < 4; ++target) {
                const auto [ty, tx] = wall_door[target];
                if (ty >= 0) {
                    info.distance[side][target] =
                        dist[static_cast<std::size_t>(ty) * n + static_cast<std::size_t>(tx)];
                }
            }
        }
        leaf_info.emplace(entry.first, std::move(info));
    }

    auto room_at_leaf = [&](std::uint64_t block_row, std::uint64_t block_col) {
        char name = 'T';
        for (std::uint64_t level = 0; level < room_levels; ++level) {
            const std::uint64_t divisor = ipow(static_cast<std::uint64_t>(n),
                                                room_levels - level - 1);
            const std::uint64_t row_digit = block_row / divisor % n;
            const std::uint64_t col_digit = block_col / divisor % n;
            const auto found = rooms.find(name);
            if (found == rooms.end()) throw std::runtime_error("Unknown recursive room.");
            name = found->second.recursive[static_cast<std::size_t>(row_digit)]
                                            [static_cast<std::size_t>(col_digit)];
        }
        return name;
    };

    std::vector<LeafNode> starts;
    const std::uint64_t start_scan_limit =
        leaf_count <= 1000000 ? leaf_count : 1000000;
    for (std::uint64_t br = 0; br < start_scan_limit; ++br) {
        char name = room_at_leaf(br, 0);
        const LeafInfo& info = leaf_info.at(name);
        if (info.door[3] >= 0) {
            starts.push_back(LeafNode{br, 0, 3});
        }
    }
    if (starts.empty()) throw std::runtime_error("No front-door opening found.");

    struct StateDistance {
        LeafNode node;
        std::uint64_t distance;
        std::uint64_t priority;
    };
    struct StateGreater {
        bool operator()(const StateDistance& left, const StateDistance& right) const {
            return left.priority > right.priority;
        }
    };

    auto heuristic = [&](const LeafNode& node) -> std::uint64_t {
        int local_x = node.side == 1 ? static_cast<int>(n - 1) :
                      node.side == 3 ? 0 :
                      -1;
        std::uint64_t global_x;
        if (local_x >= 0) {
            global_x = node.col * n + static_cast<std::uint64_t>(local_x);
        } else {
            const Room& room = rooms.at(room_at_leaf(node.row, node.col));
            int column = 0;
            for (std::size_t x = 0; x < n; ++x) {
                if ((node.side == 0 && room.mundane[0][x] == '.') ||
                    (node.side == 2 && room.mundane[n - 1][x] == '.')) {
                    column = static_cast<int>(x);
                    break;
                }
            }
            global_x = node.col * n + static_cast<std::uint64_t>(column);
        }
        return global_x >= final_width ? 0 : final_width - 1 - global_x;
    };

    std::priority_queue<StateDistance, std::vector<StateDistance>, StateGreater> queue;
    std::unordered_map<LeafNode, std::uint64_t, NodeHash> best;
    for (const LeafNode& start : starts) {
        queue.push({start, 0, heuristic(start)});
        best.emplace(start, 0);
    }

    const std::uint64_t inf = std::numeric_limits<std::uint64_t>::max();
    while (!queue.empty()) {
        StateDistance current = queue.top();
        queue.pop();
        auto found = best.find(current.node);
        if (found == best.end() || found->second != current.distance) continue;

        if (current.node.col + 1 == leaf_count && current.node.side == 1) {
            return current.distance;
        }

        char name = room_at_leaf(current.node.row, current.node.col);
        const LeafInfo& info = leaf_info.at(name);
        const Room& room = rooms.at(name);

        // Travel to the other doors inside this mundane room.
        for (unsigned target = 0; target < 4; ++target) {
            if (target == current.node.side) continue;
            std::uint64_t dist = info.distance[current.node.side][target];
            if (dist == inf) continue;
            LeafNode next{current.node.row, current.node.col, target};
            std::uint64_t next_distance = current.distance + dist;
            auto existing = best.find(next);
            if (existing == best.end() || next_distance < existing->second) {
                best[next] = next_distance;
                queue.push({next, next_distance, next_distance + heuristic(next)});
            }
        }

        // Cross to adjacent leaf rooms through matching door offsets.
        for (unsigned side = 0; side < 4; ++side) {
            if (side != current.node.side) continue;
            std::int64_t dr = 0;
            std::int64_t dc = 0;
            if (side == 0) dr = -1;
            if (side == 1) dc = 1;
            if (side == 2) dr = 1;
            if (side == 3) dc = -1;

            std::int64_t nr = static_cast<std::int64_t>(current.node.row) + dr;
            std::int64_t nc = static_cast<std::int64_t>(current.node.col) + dc;
            if (nr < 0 || nc < 0 ||
                nr >= static_cast<std::int64_t>(leaf_count) ||
                nc >= static_cast<std::int64_t>(leaf_count)) {
                continue;
            }
            char neighbor_name = room_at_leaf(static_cast<std::uint64_t>(nr),
                                               static_cast<std::uint64_t>(nc));
            const LeafInfo& neighbor_info = leaf_info.at(neighbor_name);
            unsigned opposite = (side + 2) % 4;
            if (neighbor_info.door[opposite] < 0) continue;

            const Room& neighbor_room = rooms.at(neighbor_name);
            auto door_offset = [&](const Room& room_value, unsigned door_side) -> int {
                for (std::size_t y = 0; y < n; ++y) {
                    if (door_side == 3 && room_value.mundane[y][0] == '.') return static_cast<int>(y);
                    if (door_side == 1 && room_value.mundane[y][n - 1] == '.') return static_cast<int>(y);
                }
                for (std::size_t x = 0; x < n; ++x) {
                    if (door_side == 0 && room_value.mundane[0][x] == '.') return static_cast<int>(x);
                    if (door_side == 2 && room_value.mundane[n - 1][x] == '.') return static_cast<int>(x);
                }
                return -1;
            };
            int offset_here = door_offset(room, side);
            int offset_neighbor = door_offset(neighbor_room, opposite);
            if (offset_here != offset_neighbor) continue;

            LeafNode next{static_cast<std::uint64_t>(nr),
                          static_cast<std::uint64_t>(nc), opposite};
            std::uint64_t next_distance = current.distance + 1;
            auto existing = best.find(next);
            if (existing == best.end() || next_distance < existing->second) {
                best[next] = next_distance;
                queue.push({next, next_distance, next_distance + heuristic(next)});
            }
        }
    }

    throw std::runtime_error("No route reaches the receiving department.");
}
