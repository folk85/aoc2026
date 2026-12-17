import argparse
import sys


def minimum_instructions(barcode: str) -> int:
    if not barcode or set(barcode) - set("roygbv?"):
        raise ValueError("Invalid barcode.")
    for period in range(1, len(barcode) + 1):
        colors = ["?"] * period
        for index, color in enumerate(barcode):
            slot = index % period
            if color != "?":
                if colors[slot] not in ("?", color):
                    break
                colors[slot] = color
        else:
            return period
    raise AssertionError("A barcode always has its own length as a period.")


def solve(data: str, part: int) -> int:
    if part == 1:
        lines = data.splitlines()
        if not lines:
            raise ValueError("At least one barcode is required.")
        return sum(map(minimum_instructions, lines))
    if part == 2:
        return minimum_instructions(data.replace("\n", "").replace("\r", ""))
    raise ValueError("Part must be 1 or 2.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
