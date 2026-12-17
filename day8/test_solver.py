import unittest

from solver import generate_password, solve


class SolverTests(unittest.TestCase):
    def test_examples(self):
        sample = "Seed: abcde\nPassword start: 60\nPassword length: 8\n"
        self.assertEqual(solve(sample, 1), "dceacbed")
        self.assertEqual(solve(sample, 2), "edebcaac")

    def test_against_materialized_string(self):
        word = "abc"
        for step in range(1, 25):
            word += word[step - 1:2 * step - 1][::-1]
        self.assertEqual(generate_password("abc", 1, len(word)), word)


if __name__ == "__main__":
    unittest.main()
