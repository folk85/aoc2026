import unittest

from solver import solve


class SolverTests(unittest.TestCase):
    def test_published_example(self):
        data = "57 57 55 57 76 78 57 45 43 78 43 76 43 78 57 45 57 76 43 43 76"
        self.assertEqual(solve(data, 1), 186276)
        self.assertEqual(solve(data, 2), 193050)

    def test_frequency_ties_and_invalid_input(self):
        self.assertEqual(solve("3 2 1 4", 1), 6)
        with self.assertRaises(ValueError):
            solve("1 1 2", 1)


if __name__ == "__main__":
    unittest.main()
