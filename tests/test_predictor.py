import unittest
from rv32.predictor import Predictor
class Test(unittest.TestCase):
    def test_taken(self):
        p=Predictor(); self.assertEqual([p.update(0,True) for _ in range(5)],[False,True,True,True,True])
