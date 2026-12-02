import unittest
from rv32.bits import sx,u32
class Bits(unittest.TestCase):
    def test_signed(self):
        self.assertEqual(sx(0xffffffff,32),-1)
        self.assertEqual(u32(-1),0xffffffff)
