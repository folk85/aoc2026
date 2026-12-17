import unittest

from solver import minimum_instructions, solve


FIRST = ("###################\n#@#...#@....#@....#\n#.#.#.#.###.#.#####\n"
         "#...#.#.#.#.#.#...#\n#.#####.#.#.#.#.#.#\n#....S#...#S#...#S#\n"
         "###################\n")
SECOND = ("#########################\n#@..#.#@....#@..#.#@....#\n"
          "#.###.#.#####.#.#.#####.#\n#.....#.#...#.#.#.#.#...#\n"
          "#####.#.#.###.###.#.#.###\n#....S#....S#....S#....S#\n"
          "#########################\n")
THIRD = ("#########################\n#@..#...#@....#.#@......#\n"
         "#.#.#.#.#.#####.#.#.#####\n#.#...#.#.#.....#.#.....#\n"
         "#.#######.#.###.#.#####.#\n#...#...#.#...#.#.#...#.#\n"
         "#.#.#.###.###.#.#.###.#.#\n#.#....S#.....#S#...#..S#\n"
         "#########################\n")


class SolverTests(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("\n".join((FIRST, SECOND, THIRD)), 1), 48384)
        self.assertEqual(solve("\n".join((FIRST, SECOND, THIRD)), 2), 11424)

    def test_blocked_chain(self):
        self.assertEqual(minimum_instructions("######\n#@@SS#\n######", 2), 2)


if __name__ == "__main__":
    unittest.main()
