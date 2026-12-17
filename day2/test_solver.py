import itertools
import unittest

from solver import solve


class SolverTests(unittest.TestCase):
    def test_published_examples(self):
        for program, answer in (("obbyb", 16), ("roygbv", 11), ("vbgyor", 30), ("vvvvvv", 35)):
            self.assertEqual(solve(program, 1), answer)

    def test_rearrangement_against_exhaustive_search(self):
        for program in ("rrg", "robv", "rrroy"):
            expected = max(solve("".join(p), 1) for p in set(itertools.permutations(program)))
            self.assertEqual(solve(program, 2), expected)


if __name__ == "__main__":
    unittest.main()
