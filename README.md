# Cash Flow Minimizer System

A working C++ project that minimizes settlement transactions between banks while respecting payment methods.

## Project structure

- `CMakeLists.txt` - build configuration
- `include/cashflow_minimizer.h` - public API and data types
- `src/main.cpp` - program entry point and interactive/file input
- `src/cashflow_minimizer.cpp` - core cash flow minimization algorithm
- `data/sample_input.txt` - sample dataset

## Build and run

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Run with interactive input:

```bash
./CashFlowMinimizerSystem
```

Run using sample input:

```bash
./CashFlowMinimizerSystem ../data/sample_input.txt
```

## Input format

1. Number of banks
2. Bank line: `name numMethods method1 method2 ...`
3. Number of transactions
4. Transaction line: `payer receiver amount`

## Example input

```
5
World_Bank 2 Google_Pay PayTM
Bank_B 1 Google_Pay
Bank_C 1 Google_Pay
Bank_D 1 PayTM
Bank_E 1 PayTM
4
Bank_B World_Bank 300
Bank_C World_Bank 700
Bank_D Bank_B 500
Bank_E Bank_B 500
```

## Features added

- Separate library and executable
- File-based and interactive input
- Payment-method-aware settlements
- Automatic world-bank intermediary handling
- Clean output formatting for real-life use
