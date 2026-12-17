import unittest

from solver import minimum_steps


SAMPLE = """\
Room "T":

92tt9
2929t
TTt2T
ttt29
99t9t

##.##
##..#
..#..
#...#
##.##

Room "t":

t9tt9
9t2tt
t9t9t
tt22t
9tt29

##.##
##..#
..#..
#..##
##.##

Room "9":

92229
ttt9t
t2ttt
t9t29
9tt9t

##.##
###.#
..#..
#.###
##.##

Room "2":

92299
222t2
222t2
9t222
29229

##.##
#..##
..#..
##..#
##.##
"""


class SolverTests(unittest.TestCase):
    def test_published_example(self):
        self.assertEqual(minimum_steps(SAMPLE, 0), 40)
        self.assertEqual(minimum_steps(SAMPLE, 8), 19472200)

    def test_recursive_cross(self):
        data = 'Room "T":\n\nTTT\nTTT\nTTT\n\n#.#\n...\n#.#\n'
        for depth in range(3):
            self.assertEqual(minimum_steps(data, depth), 3 ** (depth + 2) - 1)


if __name__ == "__main__":
    unittest.main()
