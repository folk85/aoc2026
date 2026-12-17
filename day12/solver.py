import argparse
from collections import deque
import heapq
import re
import sys


def parse(data: str) -> dict[str, tuple[list[str], list[str]]]:
    rooms = {}
    for block in re.split(r'(?=Room ".)', data.strip()):
        if not block.strip():
            continue
        sections = re.split(r"\n\s*\n", block.strip())
        match = re.fullmatch(r'Room "(.)":', sections[0].strip())
        if match is None or len(sections) != 3:
            raise ValueError("Invalid room definition.")
        name = match.group(1)
        recursive, mundane = sections[1].splitlines(), sections[2].splitlines()
        n = len(recursive)
        if (name in rooms or n == 0 or len(mundane) != n
                or any(len(row) != n for row in recursive + mundane)
                or any(set(row) - {".", "#"} for row in mundane)):
            raise ValueError("Invalid room dimensions or tiles.")
        rooms[name] = (recursive, mundane)
    if "T" not in rooms:
        raise ValueError("Room T is missing.")
    return rooms


def minimum_steps(data: str, expansions: int) -> int:
    rooms = parse(data)
    n = len(rooms["T"][0])
    if expansions < 0 or any(len(recursive) != n for recursive, _ in rooms.values()):
        raise ValueError("Invalid expansion count or room dimensions.")
    graphs = {}
    for name, (_, grid) in rooms.items():
        ports = []
        for offset in range(n):
            for side, (row, col) in enumerate(((0, offset), (offset, n - 1),
                                                (n - 1, offset), (offset, 0))):
                if grid[row][col] == ".":
                    ports.append((side, offset, row, col))
        distances = {}
        for side, offset, row, col in ports:
            queue = deque([(row, col)])
            seen = {(row, col): 0}
            while queue:
                r, c = queue.popleft()
                for dr, dc in ((-1, 0), (0, 1), (1, 0), (0, -1)):
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < n and 0 <= nc < n and grid[nr][nc] == "." and (nr, nc) not in seen:
                        seen[nr, nc] = seen[r, c] + 1
                        queue.append((nr, nc))
            distances[(side, offset)] = {
                (other_side, other_offset): seen[rr, cc]
                for other_side, other_offset, rr, cc in ports if (rr, cc) in seen
            }
        graphs[name] = distances

    stride = n
    for _ in range(expansions + 1):
        next_graphs = {}
        for name, (recursive, _) in rooms.items():
            edges = {}
            boundary = {}
            for row in range(n):
                for col in range(n):
                    child = graphs[recursive[row][col]]
                    for (side, offset), targets in child.items():
                        node = (row, col, side, offset)
                        edges[node] = [((row, col, s, o), cost)
                                       for (s, o), cost in targets.items()
                                       if (s, o) != (side, offset)]
                        if ((side == 0 and row == 0) or (side == 1 and col == n - 1)
                                or (side == 2 and row == n - 1) or (side == 3 and col == 0)):
                            boundary[node] = (side, (col if side % 2 == 0 else row) * stride + offset)
            for node, neighbors in edges.items():
                row, col, side, offset = node
                dr, dc = ((-1, 0), (0, 1), (1, 0), (0, -1))[side]
                neighbor = (row + dr, col + dc, (side + 2) % 4, offset)
                if neighbor in edges:
                    neighbors.append((neighbor, 1))
            contracted = {}
            for start, port in boundary.items():
                costs = {start: 0}
                queue = [(0, start)]
                while queue:
                    cost, node = heapq.heappop(queue)
                    if cost != costs[node]:
                        continue
                    for neighbor, weight in edges[node]:
                        new = cost + weight
                        if new < costs.get(neighbor, float("inf")):
                            costs[neighbor] = new
                            heapq.heappush(queue, (new, neighbor))
                reachable = {other: costs[node] for node, other in boundary.items()
                             if node != start and node in costs}
                if reachable:
                    reachable[port] = 0
                    contracted[port] = reachable
            next_graphs[name] = contracted
        graphs = next_graphs
        stride *= n
    routes = [cost for (side, _), destinations in graphs["T"].items() if side == 3
              for (target_side, _), cost in destinations.items() if target_side == 1]
    if not routes:
        raise ValueError("No route reaches the receiving department.")
    return min(routes)


def solve(data: str, part: int) -> int:
    if part != 1:
        raise ValueError("Day 12 has no computational Part Two.")
    return minimum_steps(data, 8)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1,), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
