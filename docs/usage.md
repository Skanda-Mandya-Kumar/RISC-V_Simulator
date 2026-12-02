From the repository root:

```sh
PYTHONPATH=python python3 -m rv32 examples/add.hex
cmake -S cpp -B build
cmake --build build
./build/rv32 examples/add.hex
PYTHONPATH=python python3 -m unittest discover -s tests
python3 scripts/compare.py ./build/rv32
```
