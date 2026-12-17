#pragma once

#include <map>
#include <functional>
#include <tuple>

namespace {

struct Port {
    unsigned side;
    std::uint64_t offset;
};

struct PortGraph {
    std::vector<Port> ports;
    std::vector<std::vector<std::uint64_t>> distances;
};

using PortGraphs = std::unordered_map<char, PortGraph>;
constexpr std::uint64_t unreachable = std::numeric_limits<std::uint64_t>::max();
using WeightedEdge = std::pair<std::size_t, std::uint64_t>;

std::vector<std::uint64_t> shortest_paths(
    const std::vector<std::vector<WeightedEdge>>& edges, std::size_t start) {
    std::vector<std::uint64_t> distance(edges.size(), unreachable);
    using QueueEntry = std::pair<std::uint64_t, std::size_t>;
    std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> queue;
    distance[start] = 0;
    queue.push({0, start});
    while (!queue.empty()) {
        const auto [cost, node] = queue.top();
        queue.pop();
        if (cost != distance[node]) continue;
        for (const auto& [next, weight] : edges[node]) {
            if (weight > unreachable - cost)
                throw std::overflow_error("Workshop path length overflow.");
            const auto candidate = cost + weight;
            if (candidate < distance[next]) {
                distance[next] = candidate;
                queue.push({candidate, next});
            }
        }
    }
    return distance;
}

PortGraphs mundane_port_graphs(const Rooms& rooms, std::size_t n) {
    PortGraphs result;
    for (const auto& [name, room] : rooms) {
        PortGraph graph;
        std::vector<std::size_t> cells;
        for (std::size_t offset = 0; offset < n; ++offset) {
            const std::array<std::pair<std::size_t, std::size_t>, 4> locations{{
                {0, offset}, {offset, n - 1}, {n - 1, offset}, {offset, 0}
            }};
            for (unsigned side = 0; side < 4; ++side) {
                const auto [row, col] = locations[side];
                if (room.mundane[row][col] == '.') {
                    graph.ports.push_back({side, offset});
                    cells.push_back(row * n + col);
                }
            }
        }
        std::vector<std::vector<WeightedEdge>> edges(n * n);
        for (std::size_t row = 0; row < n; ++row) {
            for (std::size_t col = 0; col < n; ++col) {
                const char tile = room.mundane[row][col];
                if (tile != '#' && tile != '.')
                    throw std::invalid_argument("Invalid mundane room tile.");
                if (tile == '#') continue;
                if (row && room.mundane[row - 1][col] == '.')
                    edges[row * n + col].push_back({(row - 1) * n + col, 1});
                if (row + 1 < n && room.mundane[row + 1][col] == '.')
                    edges[row * n + col].push_back({(row + 1) * n + col, 1});
                if (col && room.mundane[row][col - 1] == '.')
                    edges[row * n + col].push_back({row * n + col - 1, 1});
                if (col + 1 < n && room.mundane[row][col + 1] == '.')
                    edges[row * n + col].push_back({row * n + col + 1, 1});
            }
        }
        graph.distances.assign(cells.size(), std::vector<std::uint64_t>(cells.size(), unreachable));
        for (std::size_t i = 0; i < cells.size(); ++i) {
            const auto distances = shortest_paths(edges, cells[i]);
            for (std::size_t j = 0; j < cells.size(); ++j)
                graph.distances[i][j] = distances[cells[j]];
        }
        result.emplace(name, std::move(graph));
    }
    return result;
}

PortGraph contract_room(const Room& room, const PortGraphs& children,
                        std::size_t n, std::uint64_t stride) {
    using Key = std::tuple<std::size_t, std::size_t, unsigned, std::uint64_t>;
    std::map<Key, std::size_t> index;
    std::vector<std::vector<WeightedEdge>> edges;
    std::vector<std::pair<std::size_t, Port>> boundary;
    for (std::size_t row = 0; row < n; ++row) {
        for (std::size_t col = 0; col < n; ++col) {
            const auto found = children.find(room.recursive[row][col]);
            if (found == children.end())
                throw std::invalid_argument("Unknown recursive room.");
            const PortGraph& child = found->second;
            const std::size_t first = edges.size();
            edges.resize(first + child.ports.size());
            for (std::size_t i = 0; i < child.ports.size(); ++i) {
                const Port port = child.ports[i];
                index.emplace(Key{row, col, port.side, port.offset}, first + i);
                if ((port.side == 0 && row == 0) || (port.side == 1 && col + 1 == n) ||
                    (port.side == 2 && row + 1 == n) || (port.side == 3 && col == 0)) {
                    const std::uint64_t block = port.side % 2 == 0 ? col : row;
                    boundary.push_back({first + i, {port.side, block * stride + port.offset}});
                }
                for (std::size_t j = 0; j < child.ports.size(); ++j) {
                    if (i != j && child.distances[i][j] != unreachable)
                        edges[first + i].push_back({first + j, child.distances[i][j]});
                }
            }
        }
    }
    for (const auto& [key, node] : index) {
        const auto [row, col, side, offset] = key;
        std::size_t nr = row, nc = col;
        if (side == 0) { if (row == 0) continue; --nr; }
        if (side == 1) { if (col + 1 == n) continue; ++nc; }
        if (side == 2) { if (row + 1 == n) continue; ++nr; }
        if (side == 3) { if (col == 0) continue; --nc; }
        const auto neighbor = index.find(Key{nr, nc, (side + 2) % 4, offset});
        if (neighbor != index.end()) edges[node].push_back({neighbor->second, 1});
    }
    std::vector<std::vector<std::uint64_t>> distances(
        boundary.size(), std::vector<std::uint64_t>(boundary.size(), unreachable));
    std::vector<bool> useful(boundary.size(), false);
    for (std::size_t i = 0; i < boundary.size(); ++i) {
        const auto path = shortest_paths(edges, boundary[i].first);
        for (std::size_t j = 0; j < boundary.size(); ++j) {
            distances[i][j] = path[boundary[j].first];
            if (i != j && distances[i][j] != unreachable) useful[i] = true;
        }
    }
    PortGraph result;
    std::vector<std::size_t> kept;
    for (std::size_t i = 0; i < boundary.size(); ++i) {
        if (useful[i]) {
            kept.push_back(i);
            result.ports.push_back(boundary[i].second);
        }
    }
    for (const auto i : kept) {
        std::vector<std::uint64_t> row;
        for (const auto j : kept) row.push_back(distances[i][j]);
        result.distances.push_back(std::move(row));
    }
    return result;
}

std::uint64_t contracted_workshop_steps(const Rooms& rooms, std::uint64_t expansions) {
    if (rooms.find('T') == rooms.end())
        throw std::invalid_argument("Room T is missing.");
    const std::size_t n = rooms.begin()->second.recursive.size();
    for (const auto& entry : rooms)
        if (entry.second.recursive.size() != n || entry.second.mundane.size() != n)
            throw std::invalid_argument("Room dimensions differ.");
    auto graphs = mundane_port_graphs(rooms, n);
    std::uint64_t stride = n;
    for (std::uint64_t level = 0; level <= expansions; ++level) {
        if (stride > unreachable / n)
            throw std::overflow_error("Workshop dimensions overflow.");
        PortGraphs next;
        for (const auto& [name, room] : rooms)
            next.emplace(name, contract_room(room, graphs, n, stride));
        graphs = std::move(next);
        stride *= n;
    }
    const PortGraph& root = graphs.at('T');
    std::uint64_t answer = unreachable;
    for (std::size_t i = 0; i < root.ports.size(); ++i)
        for (std::size_t j = 0; j < root.ports.size(); ++j)
            if (root.ports[i].side == 3 && root.ports[j].side == 1)
                answer = std::min(answer, root.distances[i][j]);
    if (answer == unreachable)
        throw std::runtime_error("No route reaches the receiving department.");
    return answer;
}
}
