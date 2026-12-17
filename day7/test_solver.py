import unittest

from solver import resolve_location


class SolverTests(unittest.TestCase):
    def test_published_sample(self):
        data = """\
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
"""
        self.assertEqual(resolve_location(data, "SHOVEL"), (10185, 13797))

    def test_inferred_from_underdetermined_dependencies(self):
        data = "A is at 10,20\nC is +4,+6 from A\nM is between C and B\nM is between B and X\n"
        self.assertEqual(resolve_location(data, "X"), (14, 26))

    def test_missing(self):
        with self.assertRaises(ValueError):
            resolve_location("A is at 1,2\n", "X")


if __name__ == "__main__":
    unittest.main()
