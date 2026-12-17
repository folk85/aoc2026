import unittest

from solver import solve


class SolverTests(unittest.TestCase):
    def test_axis_aligned_and_rotated(self):
        self.assertEqual(solve("#...#\n.....\n.....\n.....\n#...#\n", 1), 1)
        self.assertEqual(solve("..#..\n.....\n#...#\n.....\n..#..\n", 1), 0)
        self.assertEqual(solve("..#..\n.....\n#...#\n.....\n..#..\n", 2), 1)
        self.assertEqual(solve("#####\n" * 5, 1), 30)

    def test_invalid_grid(self):
        with self.assertRaises(ValueError):
            solve("#..\n..\n", 1)


if __name__ == "__main__":
    unittest.main()
