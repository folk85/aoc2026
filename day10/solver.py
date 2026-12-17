import argparse
from collections import deque
from functools import lru_cache
import heapq
from math import prod
import sys

DIRECTIONS = ((-1, 0), (1, 0), (0, -1), (0, 1))


def minimum_instructions(region: str, part: int) -> int:
    rows = region.splitlines()
    if not rows or not rows[0] or any(
        len(row) != len(rows[0]) or set(row) - set("#.@S") for row in rows
    ):
        raise ValueError("Invalid region.")
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    free = {(r, c) for r, row in enumerate(rows) for c, tile in enumerate(row) if tile != "#"}
    robots = tuple(sorted((r, c) for r, row in enumerate(rows)
                          for c, tile in enumerate(row) if tile == "@"))
    shelters = tuple((r, c) for r, row in enumerate(rows)
                     for c, tile in enumerate(row) if tile == "S")
    if len(robots) != len(shelters):
        raise ValueError("Each robot needs its own shelter.")
    if not robots:
        return 0
    distances = []
    for shelter in shelters:
        dist = {shelter: 0}
        queue = deque([shelter])
        while queue:
            r, c = queue.popleft()
            for dr, dc in DIRECTIONS:
                pos = (r + dr, c + dc)
                if pos in free and pos not in dist:
                    dist[pos] = dist[r, c] + 1
                    queue.append(pos)
        distances.append(dist)

    @lru_cache(maxsize=None)
    def heuristic(state: tuple[tuple[int, int], ...]) -> int:
        @lru_cache(maxsize=None)
        def match(index: int, used: int) -> int:
            if index == len(state):
                return 0
            return min((distances[i].get(state[index], 10**9) + match(index + 1, used | (1 << i))
                        for i in range(len(shelters)) if not used & (1 << i)), default=10**9)
        if part == 1:
            return match(0, 0)
        return max(min(dist.get(pos, 10**9) for dist in distances) for pos in state)

    goal = set(shelters)
    best = {robots: 0}
    queue = [(heuristic(robots), 0, robots)]
    while queue:
        _, neg_distance, state = heapq.heappop(queue)
        distance = -neg_distance
        if best[state] != distance:
            continue
        if set(state) == goal:
            return distance
        occupied = set(state)
        for dr, dc in DIRECTIONS:
            if part == 1:
                candidates = []
                for pos in state:
                    moved = (pos[0] + dr, pos[1] + dc)
                    if moved in free and moved not in occupied:
                        candidates.append(tuple(sorted((occupied - {pos}) | {moved})))
            else:
                moving = {pos for pos in state if (pos[0] + dr, pos[1] + dc) in free}
                while True:
                    allowed = {pos for pos in moving if (pos[0] + dr, pos[1] + dc) not in occupied
                               or (pos[0] + dr, pos[1] + dc) in moving}
                    if allowed == moving:
                        break
                    moving = allowed
                candidates = [tuple(sorted((pos[0] + dr, pos[1] + dc) if pos in moving else pos
                                           for pos in state))]
            for candidate in candidates:
                next_distance = distance + 1
                if next_distance < best.get(candidate, 10**9):
                    estimate = heuristic(candidate)
                    if estimate < 10**9:
                        best[candidate] = next_distance
                        heapq.heappush(queue, (next_distance + estimate, -next_distance, candidate))
    raise ValueError("No instruction sequence reaches all shelters.")


def solve(data: str, part: int) -> int:
    regions = [region for region in data.strip().replace("\r\n", "\n").split("\n\n") if region]
    if not regions:
        raise ValueError("At least one region is required.")
    return prod(minimum_instructions(region, part) for region in regions)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
