#include "solver.hpp"

#include <algorithm>
#include <charconv>
#include <istream>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

using Graph = std::unordered_map<std::uint64_t, std::unordered_set<std::uint64_t>>;

std::uint64_t parse_id(const std::string& text);

Graph parse_graph(std::istream& input) {
    Graph graph;
    std::string line;
    std::size_t line_count = 0;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        ++line_count;

        const std::size_t dash = line.find('-');
        if (dash == std::string::npos || dash == 0 || dash + 1 == line.size()) {
            throw std::invalid_argument("Malformed connection line.");
        }
        const std::uint64_t left = parse_id(line.substr(0, dash));
        graph[left];

        const std::string right_text = line.substr(dash + 1);
        std::size_t start = 0;
        while (start <= right_text.size()) {
            const std::size_t comma = right_text.find(',', start);
            const std::size_t length =
                comma == std::string::npos ? right_text.size() - start : comma - start;
            if (length == 0) {
                throw std::invalid_argument("Malformed connection list.");
            }
            const std::uint64_t right =
                parse_id(right_text.substr(start, length));
            graph[left].insert(right);
            graph[right].insert(left);
            if (comma == std::string::npos) {
                break;
            }
            start = comma + 1;
        }
    }

    if (input.bad()) {
        throw std::runtime_error("Failed to read the wire connections.");
    }
    if (line_count == 0) {
        throw std::invalid_argument("At least one connection is required.");
    }
    return graph;
}

std::uint64_t parse_id(const std::string& text) {
    if (text.empty()) {
        throw std::invalid_argument("A light ID must not be empty.");
    }
    std::uint64_t value = 0;
    const char* begin = text.data();
    const char* end = begin + text.size();
    const auto result = std::from_chars(begin, end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("A light ID is not a valid number.");
    }
    return value;
}

std::unordered_map<std::uint64_t, std::size_t> distances_from(
    const Graph& graph, std::uint64_t start) {
    std::unordered_map<std::uint64_t, std::size_t> distance;
    std::vector<std::uint64_t> queue{start};
    distance[start] = 0;
    std::size_t head = 0;

    while (head < queue.size()) {
        const std::uint64_t current = queue[head++];
        const std::size_t next_distance = distance.at(current) + 1;
        for (const std::uint64_t neighbor : graph.at(current)) {
            if (distance.emplace(neighbor, next_distance).second) {
                queue.push_back(neighbor);
            }
        }
    }
    return distance;
}

std::uint64_t eccentricity(const Graph& graph, std::uint64_t start) {
    const auto distance = distances_from(graph, start);
    std::uint64_t farthest = 0;

    for (const auto& entry : distance) {
        farthest = std::max(farthest, static_cast<std::uint64_t>(entry.second));
    }

    if (distance.size() != graph.size()) {
        throw std::invalid_argument("The wire graph must be connected.");
    }
    return farthest;
}

std::uint64_t coordinate_distance(std::int64_t left, std::int64_t right) {
    if (left >= right) {
        return static_cast<std::uint64_t>(left) -
            static_cast<std::uint64_t>(right);
    }
    return static_cast<std::uint64_t>(right) -
        static_cast<std::uint64_t>(left);
}

std::uint64_t grid_distance(Coordinates left, Coordinates right) {
    const std::uint64_t x_distance = coordinate_distance(left.x, right.x);
    const std::uint64_t y_distance = coordinate_distance(left.y, right.y);
    if (x_distance > std::numeric_limits<std::uint64_t>::max() - y_distance) {
        throw std::overflow_error("Coordinate distance is too large.");
    }
    return x_distance + y_distance;
}

std::int64_t offset_coordinate(std::int64_t origin, std::int64_t offset) {
    if (offset > 0 &&
        origin > std::numeric_limits<std::int64_t>::max() - offset) {
        throw std::overflow_error("Coordinate is too large.");
    }
    if (offset < 0 &&
        origin < std::numeric_limits<std::int64_t>::min() - offset) {
        throw std::overflow_error("Coordinate is too small.");
    }
    return origin + offset;
}

}

std::uint64_t middle_light_id(std::istream& input) {
    const Graph graph = parse_graph(input);

    std::uint64_t middle = 0;
    std::uint64_t best = std::numeric_limits<std::uint64_t>::max();
    std::size_t best_count = 0;
    for (const auto& entry : graph) {
        const std::uint64_t radius = eccentricity(graph, entry.first);
        if (radius < best) {
            best = radius;
            middle = entry.first;
            best_count = 1;
        } else if (radius == best) {
            ++best_count;
        }
    }
    if (best_count != 1) {
        throw std::invalid_argument("The middle light is not unique.");
    }
    return middle;
}

Coordinates light_coordinates(std::istream& input, std::uint64_t target,
    Coordinates id1, Coordinates id2, Coordinates id3) {
    const Graph graph = parse_graph(input);
    if (!graph.contains(1) || !graph.contains(2) || !graph.contains(3) ||
        !graph.contains(target)) {
        throw std::invalid_argument("An anchor or target light is missing.");
    }

    const auto from_id1 = distances_from(graph, 1);
    const auto from_id2 = distances_from(graph, 2);
    const auto from_id3 = distances_from(graph, 3);
    if (from_id1.size() != graph.size() || from_id2.size() != graph.size() ||
        from_id3.size() != graph.size()) {
        throw std::invalid_argument("The wire graph must be connected.");
    }
    if (grid_distance(id1, id2) != from_id1.at(2) ||
        grid_distance(id1, id3) != from_id1.at(3) ||
        grid_distance(id2, id3) != from_id2.at(3)) {
        throw std::invalid_argument("Anchor coordinates do not match the graph.");
    }

    std::unordered_map<std::uint64_t, std::vector<Coordinates>> positions;
    for (const auto& entry : graph) {
        const std::uint64_t light = entry.first;
        const std::size_t target_distance = from_id1.at(light);
        if (target_distance >=
            static_cast<std::size_t>(std::numeric_limits<std::int64_t>::max())) {
            throw std::overflow_error("Graph distance is too large.");
        }
        const std::int64_t radius = static_cast<std::int64_t>(target_distance);
        auto& candidates = positions[light];
        for (std::int64_t dx = -radius; dx <= radius; ++dx) {
            const std::int64_t remaining = radius -
                static_cast<std::int64_t>(dx < 0 ? -dx : dx);
            const std::int64_t x = offset_coordinate(id1.x, dx);
            const Coordinates possible[] = {
                {x, offset_coordinate(id1.y, remaining)},
                {x, offset_coordinate(id1.y, -remaining)}
            };
            for (std::size_t index = 0; index < 2; ++index) {
                if (index == 1 && remaining == 0) {
                    continue;
                }
                const Coordinates candidate = possible[index];
                if (grid_distance(candidate, id2) == from_id2.at(light) &&
                    grid_distance(candidate, id3) == from_id3.at(light)) {
                    candidates.push_back(candidate);
                }
            }
        }
        if (candidates.empty()) {
            throw std::invalid_argument(
                "The anchor distances do not determine grid coordinates.");
        }
    }

    positions.at(1) = {id1};
    positions.at(2) = {id2};
    positions.at(3) = {id3};
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto& entry : positions) {
            std::vector<Coordinates> filtered;
            for (const Coordinates candidate : entry.second) {
                bool supported = true;
                for (const std::uint64_t neighbor : graph.at(entry.first)) {
                    const auto& neighbor_positions = positions.at(neighbor);
                    const bool has_adjacent = std::any_of(
                        neighbor_positions.begin(), neighbor_positions.end(),
                        [candidate](Coordinates neighbor_position) {
                            return grid_distance(candidate, neighbor_position) == 1;
                        });
                    if (!has_adjacent) {
                        supported = false;
                        break;
                    }
                }
                if (supported) {
                    filtered.push_back(candidate);
                }
            }
            if (filtered.empty()) {
                throw std::invalid_argument(
                    "The wire graph has no consistent grid embedding.");
            }
            if (filtered.size() != entry.second.size()) {
                entry.second = std::move(filtered);
                changed = true;
            }
        }

        std::unordered_set<std::uint64_t> singleton_lights;
        std::set<std::pair<std::int64_t, std::int64_t>> singleton_positions;
        for (const auto& entry : positions) {
            if (entry.second.size() == 1) {
                if (!singleton_positions.emplace(
                        entry.second.front().x, entry.second.front().y).second) {
                    throw std::invalid_argument(
                        "The wire graph has no unique grid embedding.");
                }
                singleton_lights.insert(entry.first);
            }
        }
        for (auto& entry : positions) {
            if (entry.second.size() == 1) {
                continue;
            }
            std::vector<Coordinates> filtered;
            for (const Coordinates candidate : entry.second) {
                bool occupied = false;
                for (const std::uint64_t singleton : singleton_lights) {
                    if (singleton != entry.first &&
                        positions.at(singleton).front().x == candidate.x &&
                        positions.at(singleton).front().y == candidate.y) {
                        occupied = true;
                        break;
                    }
                }
                if (!occupied) {
                    filtered.push_back(candidate);
                }
            }
            if (filtered.empty()) {
                throw std::invalid_argument(
                    "The wire graph has no unique grid embedding.");
            }
            if (filtered.size() != entry.second.size()) {
                entry.second = std::move(filtered);
                changed = true;
            }
        }
    }

    const auto& target_positions = positions.at(target);
    if (target_positions.size() != 1) {
        throw std::invalid_argument(
            "The target light has ambiguous coordinates.");
    }
    return target_positions.front();
}
