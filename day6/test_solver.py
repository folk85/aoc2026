import unittest

from solver import coordinates, solve


SAMPLE = "7-8\n6-9,8\n1-4,6\n5-7,6,2\n9-2,4\n3-1\n8-3\n"


class SolverTests(unittest.TestCase):
    def test_sample(self):
        self.assertEqual(solve(SAMPLE, 1), 6)
        self.assertEqual(coordinates(SAMPLE, 7, ((11, 20), (10, 22), (12, 20))), (12, 22))

    def test_inconsistent_anchors(self):
        with self.assertRaises(ValueError):
            coordinates(SAMPLE, 7, ((11, 20), (10, 23), (12, 20)))


if __name__ == "__main__":
    unittest.main()
