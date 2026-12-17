import unittest

from solver import solve


class SolverTests(unittest.TestCase):
    def test_examples(self):
        sample = "[9] [*9] [/2] [1->9] [oct] [bksp]"
        self.assertEqual(solve(sample, 1), 4268)
        self.assertEqual(solve(sample, 2), 35332647)

    def test_limit(self):
        self.assertEqual(solve("[9]", 2), 11106)
        self.assertEqual(solve("[*10000] [1]", 2), 1234)
        self.assertEqual(solve("[9] [/02]", 1), 1162)


if __name__ == "__main__":
    unittest.main()
