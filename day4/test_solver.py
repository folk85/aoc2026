import unittest

from solver import minimum_instructions, solve


class SolverTests(unittest.TestCase):
    def test_periods(self):
        for barcode, answer in (("rgbrgbrgbr", 3), ("?rv", 2), ("o??v???y", 5),
                                ("??bg?v??", 4), ("???", 1), ("r?g", 3)):
            self.assertEqual(minimum_instructions(barcode), answer)

    def test_part_one(self):
        self.assertEqual(solve("rgbrgbrgbr\n?rv\no??v???y\n??bg?v??\n??b?????\n???\n", 1), 16)

    def test_joined_barcode(self):
        self.assertEqual(solve("r?\ng\n", 2), 3)


if __name__ == "__main__":
    unittest.main()
