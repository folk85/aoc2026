import unittest

from solver import solve


SMALL = "...#..\n......\nF...F.\nL..7..\n......\n...#..\n"
LARGE = ("..........\n.|.F..|...\n..|....-..\n...L.F-..J\n"
         "L...#...-.\n.....-...|\n..7#L..|..\n|.........\n"
         "..||..-.-.\n..........\n")


class SolverTests(unittest.TestCase):
    def test_published_examples(self):
        self.assertEqual(solve(SMALL, 1), 290521)
        self.assertEqual(solve(SMALL, 2), 662985)
        self.assertEqual(solve(LARGE, 1), 1853455)
        self.assertEqual(solve(LARGE, 2), 2663193)

    def test_disconnected_loops(self):
        with self.assertRaises(ValueError):
            solve("F7#F7\nLJ#LJ\n", 2)


if __name__ == "__main__":
    unittest.main()
