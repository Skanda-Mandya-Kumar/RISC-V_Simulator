import unittest
from rv32.memory import Memory
class Mem(unittest.TestCase):
    def test_memory(self):
        m=Memory(); m.store(4,4,0x12345678)
        self.assertEqual(m.load(4,1),0x78)
        with self.assertRaises(ValueError): m.load(3,4)
