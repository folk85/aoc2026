import argparse
from collections import deque
import re
import sys


def solve(data: str, part: int) -> int:
    if part not in (1, 2):
        raise ValueError("Part must be 1 or 2.")
    text = "".join(data.split())
    buttons = re.findall(r"\[([^]]+)\]", text)
    if not buttons or "".join(f"[{button}]" for button in buttons) != text:
        raise ValueError("Malformed button document.")
    for button in buttons:
        if (button not in ("oct", "bksp") and not re.fullmatch(
            r"\d+|\*\d+|/\d+|\d+->\d+", button
        )) or (button.startswith("/") and int(button[1:]) == 0):
            raise ValueError("Invalid button: " + button)

    def press(value: int, button: str) -> int:
        if button == "oct":
            return int(oct(value)[2:])
        if button == "bksp":
            return value // 10
        if button[0] == "*":
            return value * int(button[1:])
        if button[0] == "/":
            return value // int(button[1:])
        if "->" in button:
            left, right = button.split("->")
            return int(str(value).replace(str(int(left)), str(int(right))))
        digit = str(int(button))
        return int(str(value) + digit) if value else int(digit)

    seen = {0}
    queue = deque([(0, 0)])
    while queue:
        value, depth = queue.popleft()
        if part == 1 and depth == 3:
            continue
        for button in buttons:
            result = press(value, button)
            if part == 2 and result > 9999:
                continue
            if result not in seen:
                seen.add(result)
                queue.append((result, depth + 1))
    return sum(seen)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--part", type=int, choices=(1, 2), default=1)
    print(solve(sys.stdin.read(), parser.parse_args().part))
