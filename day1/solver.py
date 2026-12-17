import argparse
from collections import Counter
from math import prod
import sys


def solve(data: str, part: int) -> int:
    counts = Counter(map(int, data.split()))
    if len(counts) < 3:
        raise ValueError("At least three distinct IDs are required.")
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    ranked = sorted(counts, key=lambda value: (
        -counts[value] if part == 1 else counts[value], value
    ))
    return prod(ranked[:3])


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
