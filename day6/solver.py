import argparse
from collections import defaultdict, deque
from math import isqrt
import sys


def parse_graph(data: str) -> dict[int, set[int]]:
    graph: dict[int, set[int]] = defaultdict(set)
    for line in data.splitlines():
        if not line:
            continue
        left, right = line.split("-")
        node = int(left)
        for token in right.split(","):
            neighbor = int(token)
            graph[node].add(neighbor)
            graph[neighbor].add(node)
    if not graph:
        raise ValueError("At least one connection is required.")
    return graph


def distances(graph: dict[int, set[int]], start: int) -> dict[int, int]:
    result = {start: 0}
    queue = deque([start])
    while queue:
        node = queue.popleft()
        for neighbor in graph[node]:
            if neighbor not in result:
                result[neighbor] = result[node] + 1
                queue.append(neighbor)
    if len(result) != len(graph):
        raise ValueError("The wire graph must be connected.")
    return result


def grid_positions(graph: dict[int, set[int]]) -> dict[int, tuple[int, int]]:
    size = isqrt(len(graph))
    corners = [node for node, neighbors in graph.items() if len(neighbors) == 2]
    if size < 2 or size * size != len(graph) or len(corners) != 4:
        raise ValueError("The wire graph must be a square grid.")
    origin = corners[0]
    d0 = distances(graph, origin)
    adjacent = [corner for corner in corners if d0[corner] == size - 1]
    if len(adjacent) != 2:
        raise ValueError("Invalid square grid corners.")
    dx = distances(graph, adjacent[0])
    result = {}
    for node in graph:
        x2 = d0[node] - dx[node] + size - 1
        if x2 % 2:
            raise ValueError("Invalid square grid distances.")
        x = x2 // 2
        result[node] = (x, d0[node] - x)
    if len(set(result.values())) != len(graph) or any(
        not (0 <= x < size and 0 <= y < size) for x, y in result.values()
    ) or any(
        abs(result[a][0] - result[b][0]) + abs(result[a][1] - result[b][1]) != 1
        for a, neighbors in graph.items() for b in neighbors
    ):
        raise ValueError("The wire graph is not a square grid.")
    return result


def coordinates(data: str, target: int, anchors: tuple[tuple[int, int], ...]) -> tuple[int, int]:
    positions = grid_positions(parse_graph(data))
    if len(anchors) != 3 or any(node not in positions for node in (1, 2, 3, target)):
        raise ValueError("An anchor or target light is missing.")
    candidates = set()
    for swap in (False, True):
        for sx in (-1, 1):
            for sy in (-1, 1):
                def transform(point: tuple[int, int]) -> tuple[int, int]:
                    x, y = point[::-1] if swap else point
                    return sx * x, sy * y

                x0, y0 = transform(positions[1])
                tx, ty = anchors[0][0] - x0, anchors[0][1] - y0
                if all(
                    (transform(positions[i])[0] + tx, transform(positions[i])[1] + ty)
                    == anchors[i - 1] for i in (1, 2, 3)
                ):
                    x, y = transform(positions[target])
                    candidates.add((x + tx, y + ty))
    if len(candidates) != 1:
        raise ValueError("The target coordinates are inconsistent or ambiguous.")
    return candidates.pop()


def solve(data: str, part: int) -> int | str:
    if part == 1:
        positions = grid_positions(parse_graph(data))
        size = isqrt(len(positions))
        if size % 2 == 0:
            raise ValueError("The middle light is not unique.")
        middle = size // 2
        return next(node for node, point in positions.items() if point == (middle, middle))
    if part == 2:
        x, y = coordinates(data, 2026, ((47, 30), (29, 59), (56, 35)))
        return f"{x},{y}"
    raise ValueError("Part must be 1 or 2.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
