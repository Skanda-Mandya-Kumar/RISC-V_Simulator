# RISC-V Simulator

**Dual-language RV32I instruction-set simulation | Python & C++17**

An educational computer architecture project exploring instruction decoding, architectural state, memory semantics and independent microarchitecture models. The two implementations execute the same machine-code programs and expose comparable architectural results.

![Simulator system architecture](docs/architecture.svg)

## Motivation

I wanted to understand what happens between a compiled instruction and the architectural state it changes, rather than treating the processor as a black box.

## Problem Statement

An ISA defines visible behavior, but decoding, sign extension, memory alignment and control flow must agree across implementations.

## Project Objectives

Explore RV32I execution semantics and compare independent Python and C++ models; distinguish functional correctness from cache and predictor modeling.

## Highlights

- Independent Python and C++17 functional execution engines.
- 32 general-purpose 32-bit registers, immutable x0 and a 32-bit program counter.
- 64 KiB byte-addressable little-endian memory with alignment checks.
- Integer arithmetic, logical operations, shifts, comparisons, branches, jumps and subword loads/stores.
- Configurable set-associative LRU cache and two-bit saturating branch predictor models.
- JSON architectural output and cross-language differential verification.

## How it works

Each core fetches a 32-bit instruction at PC, extracts opcode and operand fields, sign-extends the immediate, executes the operation, accesses memory when required and updates architectural state. Branches and jumps replace the sequential PC. ECALL and EBREAK terminate the educational simulation.

| Subsystem | Python | C++ |
|---|---|---|
| Decode | [decode.py](python/rv32/decode.py) | [decode.hpp](cpp/src/decode.hpp) |
| ALU | [alu.py](python/rv32/alu.py) | [alu.hpp](cpp/src/alu.hpp) |
| Execution | [core.py](python/rv32/core.py) | [core.hpp](cpp/src/core.hpp) |
| Memory | [memory.py](python/rv32/memory.py) | [memory.hpp](cpp/src/memory.hpp) |
| Cache | [cache.py](python/rv32/cache.py) | [cache.hpp](cpp/src/cache.hpp) |
| Predictor | [predictor.py](python/rv32/predictor.py) | [predictor.hpp](cpp/src/predictor.hpp) |

## Quick start

Requirements: Python 3, CMake 3.16+, and a C++17 compiler.

```bash
git clone https://github.com/Skanda-Mandya-Kumar/RISC-V_Simulator.git
cd RISC-V_Simulator
PYTHONPATH=python python3 -m rv32 examples/add.hex
cmake -S cpp -B build
cmake --build build
./build/rv32 examples/add.hex
```

The arithmetic example computes x1=5, x2=7 and x3=12. These are expected values, not recorded test results.

## Verification

```bash
PYTHONPATH=python python3 -m unittest discover -s tests
python3 scripts/compare.py ./build/rv32
```

| Example | Purpose | Expected result |
|---|---|---|
| add.hex | Integer arithmetic | x3 = 12 |
| loop.hex | Backward conditional branch | x1 = 0 |
| memory.hex | Store/load round trip | x3 = 42 |

The comparison harness checks registers, PC and retired instruction counts across both engines. Unit tests cover arithmetic, sign extension, memory alignment, cache eviction and predictor saturation.

## Repository layout

```text
python/rv32/   Python simulator and models
cpp/src/       C++ simulator and models
examples/      Machine-code workloads
tests/         Python unit tests
scripts/       Cross-language comparison
docs/          Architecture and usage
```

## Scope and roadmap

The current implementation is a functional interpreter, not a cycle-accurate pipeline. Cache and predictor models are standalone; CPI, IPC, pipeline forwarding and integrated memory timing are future work. Privileged execution, CSRs, interrupts and ELF loading are outside the current scope. Build and regression execution have not yet been independently verified.

[Usage](docs/usage.md) · [Architecture](docs/architecture.md) · [Limitations](docs/limitations.md)
