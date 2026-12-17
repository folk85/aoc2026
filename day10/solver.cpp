#include "solver.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <istream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct SearchNode {
    int f;
    int g;
    std::string state;
};

struct NodeGreater {
    bool operator()(const SearchNode& lhs, const SearchNode& rhs) const {
        if (lhs.f != rhs.f) {
            return lhs.f > rhs.f;
        }
        return lhs.g < rhs.g;
    }
};

std::vector<std::string> read_region_rows(std::string_view region) {
    std::vector<std::string> rows;
    std::size_t begin = 0;
    while (begin < region.size()) {
        std::size_t end = region.find('\n', begin);
        if (end == std::string_view::npos) {
            end = region.size();
        }
        std::string row(region.substr(begin, end - begin));
        if (!row.empty() && row.back() == '\r') {
            row.pop_back();
        }
        if (!row.empty()) {
            rows.push_back(std::move(row));
        }
        begin = end + 1;
    }
    if (rows.empty()) {
        throw std::invalid_argument("Region must not be empty.");
    }
    const std::size_t width = rows.front().size();
    for (const std::string& row : rows) {
        if (row.size() != width) {
            throw std::invalid_argument("Region rows must have equal widths.");
        }
    }
    return rows;
}

std::string encode_state(const std::vector<int>& positions) {
    std::string key;
    key.reserve(positions.size() * sizeof(std::uint32_t));
    for (int position : positions) {
        const std::uint32_t value = static_cast<std::uint32_t>(position);
        key.push_back(static_cast<char>(value & 0xff));
        key.push_back(static_cast<char>((value >> 8) & 0xff));
        key.push_back(static_cast<char>((value >> 16) & 0xff));
        key.push_back(static_cast<char>((value >> 24) & 0xff));
    }
    return key;
}

std::vector<int> decode_state(const std::string& key) {
    std::vector<int> positions;
    positions.reserve(key.size() / sizeof(std::uint32_t));
    for (std::size_t i = 0; i < key.size(); i += sizeof(std::uint32_t)) {
        std::uint32_t value = 0;
        value |= static_cast<unsigned char>(key[i]);
        value |= static_cast<std::uint32_t>(static_cast<unsigned char>(key[i + 1])) << 8;
        value |= static_cast<std::uint32_t>(static_cast<unsigned char>(key[i + 2])) << 16;
        value |= static_cast<std::uint32_t>(static_cast<unsigned char>(key[i + 3])) << 24;
        positions.push_back(static_cast<int>(value));
    }
    return positions;
}

std::vector<int> shortest_distances(
    const std::vector<std::string>& rows,
    int source,
    int width) {
    const int height = static_cast<int>(rows.size());
    const int cell_count = width * height;
    const int infinity = std::numeric_limits<int>::max() / 4;
    std::vector<int> distance(static_cast<std::size_t>(cell_count), infinity);
    std::queue<int> queue;
    distance[static_cast<std::size_t>(source)] = 0;
    queue.push(source);
    const std::array<int, 4> dr{-1, 1, 0, 0};
    const std::array<int, 4> dc{0, 0, -1, 1};
    while (!queue.empty()) {
        const int position = queue.front();
        queue.pop();
        const int r = position / width;
        const int c = position % width;
        for (std::size_t i = 0; i < dr.size(); ++i) {
            const int nr = r + dr[i];
            const int nc = c + dc[i];
            if (nr < 0 || nc < 0 || nr >= height || nc >= width) {
                continue;
            }
            const char tile = rows[static_cast<std::size_t>(nr)]
                                  [static_cast<std::size_t>(nc)];
            if (tile == '#') {
                continue;
            }
            const int next = nr * width + nc;
            if (distance[static_cast<std::size_t>(next)] == infinity) {
                distance[static_cast<std::size_t>(next)] =
                    distance[static_cast<std::size_t>(position)] + 1;
                queue.push(next);
            }
        }
    }
    return distance;
}

int matching_heuristic(
    const std::vector<int>& robot_positions,
    const std::vector<int>& shelters,
    const std::vector<std::vector<int>>& shelter_distances) {
    const int n = static_cast<int>(robot_positions.size());
    const int infinity = std::numeric_limits<int>::max() / 4;
    std::vector<std::vector<int>> dp(
        static_cast<std::size_t>(n + 1),
        std::vector<int>(static_cast<std::size_t>(1) << n, infinity));
    dp[0][0] = 0;
    for (int robot = 0; robot < n; ++robot) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (dp[static_cast<std::size_t>(robot)][static_cast<std::size_t>(mask)] ==
                infinity) {
                continue;
            }
            for (int shelter = 0; shelter < n; ++shelter) {
                if ((mask & (1 << shelter)) != 0) {
                    continue;
                }
                const int distance =
                    shelter_distances[static_cast<std::size_t>(shelter)]
                                     [static_cast<std::size_t>(robot_positions[
                                         static_cast<std::size_t>(robot)])];
                if (distance == infinity) {
                    continue;
                }
                int& target =
                    dp[static_cast<std::size_t>(robot + 1)]
                      [static_cast<std::size_t>(mask | (1 << shelter))];
                target = std::min(target,
                    dp[static_cast<std::size_t>(robot)]
                      [static_cast<std::size_t>(mask)] + distance);
            }
        }
    }
    (void)shelters;
    return dp[static_cast<std::size_t>(n)][static_cast<std::size_t>((1 << n) - 1)];
}

std::vector<std::string> read_regions(std::istream& input) {
    std::vector<std::string> regions;
    std::vector<std::string> region_rows;
    const auto append_region = [&regions, &region_rows]() {
        if (region_rows.empty()) {
            return;
        }
        std::string region;
        for (std::size_t i = 0; i < region_rows.size(); ++i) {
            if (i != 0) {
                region.push_back('\n');
            }
            region += region_rows[i];
        }
        regions.push_back(std::move(region));
        region_rows.clear();
    };

    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            append_region();
        } else {
            region_rows.push_back(line);
        }
    }
    if (input.bad()) {
        throw std::runtime_error("Failed to read regions.");
    }
    append_region();
    if (regions.empty()) {
        throw std::invalid_argument("At least one region is required.");
    }
    return regions;
}

} // namespace

std::uint64_t minimum_instructions_for_region(std::string_view region) {
    const std::vector<std::string> rows = read_region_rows(region);
    const int width = static_cast<int>(rows.front().size());
    const int height = static_cast<int>(rows.size());
    std::vector<int> robots;
    std::vector<int> shelters;
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            const char tile = rows[static_cast<std::size_t>(r)]
                                  [static_cast<std::size_t>(c)];
            const int position = r * width + c;
            if (tile == '@') {
                robots.push_back(position);
            } else if (tile == 'S') {
                shelters.push_back(position);
            }
        }
    }
    if (robots.empty()) {
        return 0;
    }
    if (robots.size() != shelters.size()) {
        throw std::invalid_argument("Each robot region must have equal robots and shelters.");
    }

    std::vector<std::vector<int>> shelter_distances;
    shelter_distances.reserve(shelters.size());
    for (int shelter : shelters) {
        shelter_distances.push_back(shortest_distances(rows, shelter, width));
    }

    std::sort(robots.begin(), robots.end());
    std::string start = encode_state(robots);
    const int infinity = std::numeric_limits<int>::max() / 4;
    std::unordered_map<std::string, int> best;
    best.emplace(start, 0);
    std::priority_queue<SearchNode, std::vector<SearchNode>, NodeGreater> queue;
    const int start_h = matching_heuristic(
        robots, shelters, shelter_distances);
    queue.push({start_h, 0, start});

    while (!queue.empty()) {
        SearchNode node = queue.top();
        queue.pop();
        if (best.find(node.state) == best.end() ||
            best[node.state] != node.g) {
            continue;
        }

        std::vector<int> positions = decode_state(node.state);
        bool goal = true;
        for (int position : positions) {
            if (std::find(shelters.begin(), shelters.end(), position) ==
                shelters.end()) {
                goal = false;
                break;
            }
        }
        if (goal) {
            return static_cast<std::uint64_t>(node.g);
        }

        std::vector<unsigned char> occupied(
            static_cast<std::size_t>(height * width), 0);
        for (int position : positions) {
            occupied[static_cast<std::size_t>(position)] = 1;
        }

        const std::array<int, 4> dr{-1, 1, 0, 0};
        const std::array<int, 4> dc{0, 0, -1, 1};
        for (std::size_t i = 0; i < positions.size(); ++i) {
            const int position = positions[i];
            const int r = position / width;
            const int c = position % width;
            for (std::size_t direction = 0; direction < dr.size(); ++direction) {
                const int nr = r + dr[direction];
                const int nc = c + dc[direction];
                if (nr < 0 || nc < 0 || nr >= height || nc >= width) {
                    continue;
                }
                const char tile =
                    rows[static_cast<std::size_t>(nr)]
                        [static_cast<std::size_t>(nc)];
                if (tile == '#') {
                    continue;
                }
                const int next = nr * width + nc;
                if (occupied[static_cast<std::size_t>(next)] != 0) {
                    continue;
                }

                std::vector<int> next_positions = positions;
                next_positions[i] = next;
                std::sort(next_positions.begin(), next_positions.end());
                std::string next_key = encode_state(next_positions);
                const int next_g = node.g + 1;
                if (best.find(next_key) == best.end() ||
                    next_g < best[next_key]) {
                    best[next_key] = next_g;
                    const int heuristic =
                        matching_heuristic(next_positions,
                                           shelters,
                                           shelter_distances);
                    if (heuristic < infinity) {
                        queue.push({next_g + heuristic, next_g, next_key});
                    }
                }
            }
        }
    }
    throw std::runtime_error("No instruction plan can place all robots in shelters.");
}

std::uint64_t minimum_instructions_product(std::istream& input) {
    std::uint64_t product = 1;
    for (const std::string& region : read_regions(input)) {
        product *= minimum_instructions_for_region(region);
    }
    return product;
}

std::uint64_t minimum_broadcast_instructions_for_region(std::string_view region) {
    const std::vector<std::string> rows = read_region_rows(region);
    const int width = static_cast<int>(rows.front().size());
    const int height = static_cast<int>(rows.size());
    const int cell_count = width * height;
    std::vector<int> robots;
    std::vector<int> shelters;
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            const char tile = rows[static_cast<std::size_t>(r)]
                                  [static_cast<std::size_t>(c)];
            const int position = r * width + c;
            if (tile == '@') {
                robots.push_back(position);
            } else if (tile == 'S') {
                shelters.push_back(position);
            }
        }
    }
    if (robots.empty()) {
        return 0;
    }
    if (robots.size() != shelters.size()) {
        throw std::invalid_argument("Each robot region must have equal robots and shelters.");
    }

    std::vector<int> distance_to_shelter(
        static_cast<std::size_t>(cell_count),
        std::numeric_limits<int>::max() / 4);
    for (int shelter : shelters) {
        const std::vector<int> distances = shortest_distances(rows, shelter, width);
        for (int position = 0; position < cell_count; ++position) {
            int& current = distance_to_shelter[static_cast<std::size_t>(position)];
            current = std::min(current, distances[static_cast<std::size_t>(position)]);
        }
    }

    std::sort(robots.begin(), robots.end());
    const std::string start = encode_state(robots);
    const int infinity = std::numeric_limits<int>::max() / 4;
    const auto heuristic = [&distance_to_shelter, infinity](
                              const std::vector<int>& positions) {
        int estimate = 0;
        for (int position : positions) {
            const int distance =
                distance_to_shelter[static_cast<std::size_t>(position)];
            if (distance == infinity) {
                return infinity;
            }
            estimate = std::max(estimate, distance);
        }
        return estimate;
    };

    std::unordered_map<std::string, int> best;
    best.emplace(start, 0);
    std::priority_queue<SearchNode, std::vector<SearchNode>, NodeGreater> queue;
    queue.push({heuristic(robots), 0, start});
    const std::array<int, 4> dr{-1, 1, 0, 0};
    const std::array<int, 4> dc{0, 0, -1, 1};

    while (!queue.empty()) {
        SearchNode node = queue.top();
        queue.pop();
        const auto best_node = best.find(node.state);
        if (best_node == best.end() || best_node->second != node.g) {
            continue;
        }

        const std::vector<int> positions = decode_state(node.state);
        bool goal = true;
        for (int position : positions) {
            if (rows[static_cast<std::size_t>(position / width)]
                    [static_cast<std::size_t>(position % width)] != 'S') {
                goal = false;
                break;
            }
        }
        if (goal) {
            return static_cast<std::uint64_t>(node.g);
        }

        std::vector<int> occupied(static_cast<std::size_t>(cell_count), -1);
        for (std::size_t i = 0; i < positions.size(); ++i) {
            occupied[static_cast<std::size_t>(positions[i])] =
                static_cast<int>(i);
        }

        for (std::size_t direction = 0; direction < dr.size(); ++direction) {
            std::vector<unsigned char> moving(positions.size(), 0);
            for (std::size_t i = 0; i < positions.size(); ++i) {
                const int position = positions[i];
                const int r = position / width + dr[direction];
                const int c = position % width + dc[direction];
                if (r >= 0 && c >= 0 && r < height && c < width &&
                    rows[static_cast<std::size_t>(r)]
                        [static_cast<std::size_t>(c)] != '#') {
                    moving[i] = 1;
                }
            }

            bool changed = true;
            while (changed) {
                changed = false;
                for (std::size_t i = 0; i < positions.size(); ++i) {
                    if (moving[i] == 0) {
                        continue;
                    }
                    const int target =
                        positions[i] + dr[direction] * width + dc[direction];
                    const int other = occupied[static_cast<std::size_t>(target)];
                    if (other >= 0 &&
                        moving[static_cast<std::size_t>(other)] == 0) {
                        moving[i] = 0;
                        changed = true;
                    }
                }
            }

            std::vector<int> next_positions;
            next_positions.reserve(positions.size());
            for (std::size_t i = 0; i < positions.size(); ++i) {
                const int delta = dr[direction] * width + dc[direction];
                next_positions.push_back(
                    positions[i] + (moving[i] != 0 ? delta : 0));
            }
            std::sort(next_positions.begin(), next_positions.end());
            if (next_positions == positions) {
                continue;
            }

            const std::string next_key = encode_state(next_positions);
            const int next_g = node.g + 1;
            const auto previous = best.find(next_key);
            if (previous != best.end() && previous->second <= next_g) {
                continue;
            }
            const int next_h = heuristic(next_positions);
            if (next_h == infinity) {
                continue;
            }
            best[next_key] = next_g;
            queue.push({next_g + next_h, next_g, next_key});
        }
    }
    throw std::runtime_error(
        "No broadcast instruction sequence can place all robots in shelters.");
}

std::uint64_t minimum_broadcast_instructions_product(std::istream& input) {
    std::uint64_t product = 1;
    for (const std::string& region : read_regions(input)) {
        product *= minimum_broadcast_instructions_for_region(region);
    }
    return product;
}
