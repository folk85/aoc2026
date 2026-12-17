import argparse
from math import isqrt
import sys


def generate_password(seed: str, start: int, length: int) -> str:
    if not seed or start <= 0 or length <= 0:
        raise ValueError("Invalid password parameters.")

    def character(index: int) -> str:
        while index >= len(seed):
            offset = index - len(seed)
            step = (isqrt(8 * offset + 1) - 1) // 2 + 1
            previous = step - 1
            source = 2 * previous - (offset - previous * step // 2)
            if (step > 1 and len(seed) < 2) or source >= len(seed) + previous * step // 2:
                raise ValueError("Seed cannot be extended far enough.")
            index = source
        return seed[index]

    return "".join(character(index) for index in range(start - 1, start - 1 + length))


def solve(data: str, part: int) -> str:
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    fields = dict(line.split(":", 1) for line in data.splitlines() if ":" in line)
    seed = fields["Seed"].strip()
    start = int(fields["Password start"]) + (100_000_000_000_000 if part == 2 else 0)
    return generate_password(seed, start, int(fields["Password length"]))


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
