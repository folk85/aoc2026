import argparse
from itertools import combinations
import sys


def solve(data: str, part: int) -> int:
    grid = data.splitlines()
    if not grid or not grid[0] or any(
        len(row) != len(grid[0]) or set(row) - {".", "#"} for row in grid
    ):
        raise ValueError("Expected a nonempty rectangular grid of . and #.")
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    trees = {(r, c) for r, row in enumerate(grid)
             for c, cell in enumerate(row) if cell == "#"}
    if part == 1:
        return sum(
            (r, c + side) in trees and (r + side, c) in trees
            and (r + side, c + side) in trees
            for r, c in trees
            for side in range(1, min(len(grid) - r, len(grid[0]) - c))
        )
    count = 0
    for (r1, c1), (r2, c2) in combinations(trees, 2):
        sr, sc, dr, dc = r1 + r2, c1 + c2, r2 - r1, c2 - c1
        if (sr - dc) % 2 or (sc + dr) % 2:
            continue
        if ((sr - dc) // 2, (sc + dr) // 2) in trees and (
            (sr + dc) // 2, (sc - dr) // 2
        ) in trees:
            count += 1
    return count // 2


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
