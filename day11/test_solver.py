import unittest

from solver import count_locations, execute, solve


SAMPLE = """\
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
"""


class SolverTests(unittest.TestCase):
    def test_published_example(self):
        self.assertEqual(solve(SAMPLE, 1), 3545)
        self.assertEqual(solve(SAMPLE, 2), 40)

    def test_reverse_against_brute_force(self):
        program = "acc = acc + 3 if acc < 2\nacc = 5 - acc if acc > -1\n"
        for target in range(-10, 11):
            expected = sum(execute(program, start) == target for start in range(-50, 51))
            self.assertEqual(count_locations(program, target), expected)


if __name__ == "__main__":
    unittest.main()
