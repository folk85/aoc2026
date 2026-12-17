import argparse
from collections import Counter
import sys

COLORS = "roygbv"


def solve(data: str, part: int) -> int:
    program = data.strip()
    if not program or any(color not in COLORS for color in program):
        raise ValueError("Expected a nonempty waypoint program.")
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    current = 0
    total = 0
    remaining = Counter(program)
    for instruction in program:
        if part == 2:
            instruction = max(
                (color for color in COLORS if remaining[color]),
                key=lambda color: (COLORS.index(color) - current) % 6 or 6,
            )
            remaining[instruction] -= 1
        target = COLORS.index(instruction)
        total += (target - current) % 6 or 6
        current = target
    return total


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
