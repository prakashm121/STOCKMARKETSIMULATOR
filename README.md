# Stock Market Simulator

A small, educational C++ command-line program that simulates basic stock market operations and records transactions.

## About the project

The Stock Market Simulator provides a simplified model of trading so you can experiment with fundamental concepts such as stock representation, buy/sell transactions, and persistent transaction logging. It intentionally keeps rules simple to make the code easy to read and modify.

Primary goals:

- Teach basic C++ class and header/implementation separation.
- Demonstrate simple file-based persistence (transactions saved in `transactions.txt`).
- Provide a minimal CLI for running and testing trading operations.

Typical extensions you can add:

- Order matching between buy and sell orders
- Time-series price simulation or market events
- Portfolio valuation and reporting
- A UI (web or GUI) that interacts with the core simulation

## Features

- Represents stocks with symbol, price, and quantity.
- Records buy/sell transactions with timestamps to `transactions.txt`.
- Small codebase suitable for learning or hacking on trading logic.

## Files in this repository

- `Stock.h`, `Stock.cpp` — Stock class (symbol, price, quantity, helpers)
- `Transaction.h`, `Transaction.cpp` — Transaction struct and helpers for reading/writing
- `StockMarketSimulator.cpp` — main runner; loads data, accepts commands, writes transactions
- `transactions.txt` — plaintext transaction history used by the simulator
- `LICENSE` — repository license

## Build & run (Windows)

Using g++ (MinGW / MSYS2):

```cmd
cd /d E:\C++\STOCKMARKETSIMULATOR
g++ -std=c++17 Stock.cpp Transaction.cpp StockMarketSimulator.cpp -o StockMarketSimulator.exe
.\StockMarketSimulator.exe
```

Using Visual Studio (MSVC):

1. Create an Empty Project and add the `.cpp` and `.h` files.
2. Set the C++ language standard to C++17 in Project Properties and build.

## Usage

- Run the program and follow on-screen prompts (if any).
- Transactions are appended to `transactions.txt`, which you can open in a text editor to inspect history.

## Contributing

- Fork the repo and open a pull request. Small, focused changes are easiest to review.

## License

See the `LICENSE` file at the repository root.
