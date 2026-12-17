import argparse
import re
import sys

INSTRUCTION = re.compile(
    r"acc = (?:(acc) \+ (-?\d+)|(-?\d+) - acc)(?: if acc ([<>]) (-?\d+))?"
)


def parse(data: str) -> list[tuple[bool, int, str | None, int | None]]:
    program = []
    for line in data.splitlines():
        if not line:
            continue
        match = INSTRUCTION.fullmatch(line)
        if match is None:
            raise ValueError(f"Invalid instruction: {line}")
        add, add_value, subtract_value, condition, threshold = match.groups()
        program.append((not bool(add), int(subtract_value if not add else add_value),
                        condition, int(threshold) if threshold is not None else None))
    return program


def execute(data: str, initial: int) -> int:
    value = initial
    for subtract, operand, condition, threshold in parse(data):
        if condition == "<" and threshold is not None and value >= threshold:
            continue
        if condition == ">" and threshold is not None and value <= threshold:
            continue
        value = operand - value if subtract else value + operand
    return value


def count_locations(data: str, target: int) -> int:
    intervals = [(target, target)]
    for subtract, operand, condition, threshold in reversed(parse(data)):
        previous = []
        for low, high in intervals:
            if condition == "<" and threshold is not None and high >= threshold:
                previous.append((max(low, threshold), high))
            if condition == ">" and threshold is not None and low <= threshold:
                previous.append((low, min(high, threshold)))
            if subtract:
                a, b = operand - high, operand - low
            else:
                a, b = low - operand, high - operand
            if condition == "<" and threshold is not None:
                b = min(b, threshold - 1)
            if condition == ">" and threshold is not None:
                a = max(a, threshold + 1)
            if a <= b:
                previous.append((a, b))
        intervals = []
        for low, high in sorted(previous):
            if intervals and low <= intervals[-1][1] + 1:
                intervals[-1] = (intervals[-1][0], max(intervals[-1][1], high))
            else:
                intervals.append((low, high))
    return sum(high - low + 1 for low, high in intervals)


def solve(data: str, part: int) -> int:
    if part == 1:
        return execute(data, 2026)
    if part == 2:
        return count_locations(data, 2026)
    raise ValueError("Part must be 1 or 2.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
