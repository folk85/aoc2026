import argparse
from collections import deque
import sys

SHAPES = {"|": 5, "-": 10, "F": 6, "7": 12, "L": 3, "J": 9}
WEIGHTS = {"|": 2, "-": 3, "F": 5, "7": 7, "L": 11, "J": 13}
DIRECTIONS = ((-1, 0, 1, 4), (0, 1, 2, 8), (1, 0, 4, 1), (0, -1, 8, 2))


def solve(data: str, part: int) -> int:
    rows = [row for row in data.splitlines() if row]
    if not rows or not rows[0] or any(
        len(row) != len(rows[0]) or set(row) - set(".#|-F7LJ") for row in rows
    ):
        raise ValueError("Invalid board.")
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    height, width = len(rows), len(rows[0])
    cells = [(r, c) for r in range(height) for c in range(width) if rows[r][c] != "#"]
    neighbors = {}
    for r, c in cells:
        neighbors[r, c] = [((r + dr, c + dc), bit, opposite)
                           for dr, dc, bit, opposite in DIRECTIONS]

    if part == 1:
        known = {(r, c): SHAPES[rows[r][c]] for r, c in cells if rows[r][c] != "."}
        changed = True
        while changed:
            changed = False
            for cell in cells:
                if cell in known:
                    continue
                valid = []
                for mask in SHAPES.values():
                    if all(
                        not (mask & bit) if neighbor not in neighbors else
                        neighbor not in known or bool(mask & bit) == bool(known[neighbor] & opposite)
                        for neighbor, bit, opposite in neighbors[cell]
                    ):
                        valid.append(mask)
                if len(valid) == 1:
                    known[cell] = valid[0]
                    changed = True
    else:
        domains = {cell: ({SHAPES[rows[cell[0]][cell[1]]]} if rows[cell[0]][cell[1]] != "."
                          else set(SHAPES.values())) for cell in cells}

        def search(current: dict[tuple[int, int], set[int]]) -> dict[tuple[int, int], set[int]] | None:
            queue = deque(current)
            queued = set(current)
            while queue:
                cell = queue.popleft()
                queued.remove(cell)
                allowed = {mask for mask in current[cell] if all(
                    not (mask & bit) if neighbor not in current else
                    any(bool(mask & bit) == bool(other & opposite) for other in current[neighbor])
                    for neighbor, bit, opposite in neighbors[cell]
                )}
                if not allowed:
                    return None
                if allowed != current[cell]:
                    current[cell] = allowed
                    for neighbor, _, _ in neighbors[cell]:
                        if neighbor in current and neighbor not in queued:
                            queued.add(neighbor)
                            queue.append(neighbor)
            if not current:
                return None
            seen = {next(iter(current))}
            pending = list(seen)
            while pending:
                cell = pending.pop()
                for neighbor, bit, opposite in neighbors[cell]:
                    if (neighbor in current and neighbor not in seen
                            and any(mask & bit for mask in current[cell])
                            and any(mask & opposite for mask in current[neighbor])):
                        seen.add(neighbor)
                        pending.append(neighbor)
            if len(seen) != len(current):
                return None
            choices = [cell for cell in current if len(current[cell]) > 1]
            if not choices:
                return current
            cell = min(choices, key=lambda item: len(current[item]))
            for mask in sorted(current[cell]):
                branch = current.copy()
                branch[cell] = {mask}
                result = search(branch)
                if result is not None:
                    return result
            return None

        result = search(domains)
        if result is None:
            raise ValueError("The board has no single-loop repair.")
        known = {cell: next(iter(masks)) for cell, masks in result.items()}

    weights = {mask: WEIGHTS[shape] for shape, mask in SHAPES.items()}
    return sum(weights[mask] * (1 + r + 1000 * c) for (r, c), mask in known.items())


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
