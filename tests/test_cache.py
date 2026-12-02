import unittest
from rv32.cache import Cache
class Test(unittest.TestCase):
    def test_lru(self):
        c=Cache(1,2,4)
        self.assertEqual([c.access(x) for x in [0,4,0,8,4]],[False,False,True,False,False])
