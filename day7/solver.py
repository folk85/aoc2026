import argparse
from collections import defaultdict
from fractions import Fraction
import re
import sys


def resolve_location(data: str, target: str) -> tuple[int, int]:
    rules = defaultdict(list)
    for line in data.splitlines():
        if not line:
            continue
        match = re.fullmatch(r"([A-Z]+) is (.+)", line)
        if not match:
            raise ValueError("Invalid location instruction.")
        name, rule = match.groups()
        if rule.startswith("at "):
            x, y = map(int, rule[3:].split(","))
            rules[name].append(("at", (x, y)))
        elif rule.startswith("between "):
            first, second = rule[8:].split(" and ")
            rules[name].append(("between", first, second))
        else:
            offset, base = rule.split(" from ")
            x, y = map(int, offset.split(","))
            rules[name].append(("offset", base, (x, y)))

    memo = {}
    visiting = set()

    def resolve(name: str) -> tuple[int, int]:
        if name in memo:
            return memo[name]
        if name in visiting or name not in rules:
            raise ValueError("Unknown or cyclic location.")
        visiting.add(name)
        candidates = []
        for rule in rules[name]:
            if rule[0] == "at":
                point = rule[1]
            elif rule[0] == "offset":
                base = resolve(rule[1])
                point = (base[0] + rule[2][0], base[1] + rule[2][1])
            else:
                a, b = resolve(rule[1]), resolve(rule[2])
                if (a[0] + b[0]) % 2 or (a[1] + b[1]) % 2:
                    raise ValueError("Non-integer midpoint.")
                point = ((a[0] + b[0]) // 2, (a[1] + b[1]) // 2)
            candidates.append(point)
        visiting.remove(name)
        if any(point != candidates[0] for point in candidates):
            raise ValueError("Conflicting location instructions.")
        memo[name] = candidates[0]
        return memo[name]

    try:
        return resolve(target)
    except ValueError:
        pass

    # Sparse exact elimination also handles cyclic and reverse dependencies.
    equations = []
    for name, entries in rules.items():
        for rule in entries:
            row = defaultdict(Fraction)
            row[name] += 2 if rule[0] == "between" else 1
            x = y = 0
            if rule[0] == "at":
                x, y = rule[1]
            elif rule[0] == "offset":
                row[rule[1]] -= 1
                x, y = rule[2]
            else:
                row[rule[1]] -= 1
                row[rule[2]] -= 1
            equations.append(({key: Fraction(value) for key, value in row.items() if value},
                              Fraction(x), Fraction(y)))
    pivots = {}
    for row, x, y in equations:
        while row:
            name = min(row)
            if name not in pivots:
                factor = row[name]
                pivots[name] = ({key: value / factor for key, value in row.items()},
                                x / factor, y / factor)
                break
            pivot, px, py = pivots[name]
            factor = row[name]
            for key, value in pivot.items():
                row[key] = row.get(key, 0) - factor * value
                if not row[key]:
                    del row[key]
            x -= factor * px
            y -= factor * py
        else:
            if x or y:
                raise ValueError("Conflicting location instructions.")
    if target not in pivots:
        raise ValueError("Location is underdetermined.")
    row, x, y = pivots[target]
    row = dict(row)
    for name in sorted(pivots):
        if name == target or name not in row:
            continue
        pivot, px, py = pivots[name]
        factor = row[name]
        for key, value in pivot.items():
            row[key] = row.get(key, 0) - factor * value
            if not row[key]:
                del row[key]
        x -= factor * px
        y -= factor * py
    if set(row) != {target} or x.denominator != 1 or y.denominator != 1:
        raise ValueError("Location is underdetermined or non-integral.")
    return int(x), int(y)


def solve(data: str, part: int) -> str:
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    x, y = resolve_location(data, "SHOVEL" if part == 1 else "X")
    return f"{x},{y}"


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
