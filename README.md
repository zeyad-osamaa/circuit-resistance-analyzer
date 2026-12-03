# Circuit Resistance Analyzer

A C++ command-line tool that calculates the total resistance of a circuit made of nested series and parallel blocks. The input is parsed recursively, so blocks can be nested to any depth.

## Input format

- `S` starts a series block, `P` starts a parallel block (lowercase works too).
- Resistor values follow, separated by spaces or commas. Decimals are allowed.
- `e` closes the current block.
- A block can contain other blocks.

A series block needs at least 1 element. A parallel block needs at least 2. Each block can hold up to 20 elements.

## Examples

| Input | Meaning | Output |
|---|---|---|
| `S 10 20 30 e` | 10, 20 and 30 ohms in series | 60 ohms |
| `P 20 30 e` | 20 and 30 ohms in parallel | 12 ohms |
| `S 10 P 20 30 e e` | 10 ohms in series with (20 parallel 30) | 22 ohms |
| `P 10 S 5 5 e e` | 10 ohms in parallel with (5 + 5) | 5 ohms |

Invalid input prints `Incorrect Input` or `Wrong Description` and exits with code 1.

## Build and run

```bash
g++ -std=c++17 -Wall -o circuit_analyzer circuit_analyzer.cpp
./circuit_analyzer
```

## How it works

`circuit_conditions` reads the block type, then walks the input. Numbers go into the block's resistor list. When it finds another `S` or `P`, it calls itself to evaluate the inner block and stores the result as one resistor. On `e` it returns the series sum or the parallel equivalent (1 / sum of 1/R).
