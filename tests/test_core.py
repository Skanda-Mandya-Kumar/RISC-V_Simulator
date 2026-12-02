import unittest
from rv32.core import Core
class CPU(unittest.TestCase):
    def test_add(self):
        c=Core()
        for i,w in enumerate([0x00500093,0x00700113,0x002081b3,0x00100013,0x00100073]): c.mem.store(i*4,4,w)
        c.run(); self.assertEqual(c.reg[3],12); self.assertEqual(c.reg[0],0)
