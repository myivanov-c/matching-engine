# Matching Engine (v1)

![CI](https://github.com/myivanov-c/matching-engine/actions/workflows/ci.yml/badge.svg)

A single-threaded limit order book and matching engine in C++20, with strict price-time priority.
Header-only, no dependencies beyond the standard library.

## Features

- Limit orders on both sides of the book (bid / ask)
- Price-time priority: best price first, and within a price level the oldest order first
- Trades execute at the price of the resting order (the one already in the book)
- Partial fills: whatever is not filled by an incoming order rests in the book
- Cancel by order ID
- Queries: best bid / best ask, number of orders and total quantity at a price level

## Example

```cpp
#include "order_book.hpp"

OrderBook book;

book.add_limit(Side::ask, 101, 30);   // resting sell: 30 @ 101
book.add_limit(Side::ask, 101, 20);   // resting sell: 20 @ 101 (arrived second)
book.add_limit(Side::ask, 102, 100);  // resting sell: 100 @ 102

auto result = book.add_limit(Side::bid, 105, 60);   // incoming buy: 60, limit 105

// result->trades:
//   30 @ 101  (against the first sell)
//   20 @ 101  (against the second sell)
//   10 @ 102
// result->quantityLeftToTrade == 0, so nothing rests on the bid side
// book.best_ask() == 102, with 90 left at that level
```

## Build and test

Requires CMake 3.20+ and a C++20 compiler. GoogleTest is downloaded automatically.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

With AddressSanitizer and UndefinedBehaviorSanitizer:

```bash
cmake -S . -B build-asan -DENABLE_SANITIZERS=ON
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

## API

| Function | Description |
|---|---|
| `add_limit(side, price, quantity)` | Matches against the opposite side, then rests any remainder. Returns the order ID, the trades generated and the quantity left, or `std::nullopt` if price or quantity are not positive. |
| `cancel(id)` | Removes a resting order. Returns `false` if the ID does not exist (never existed, already filled, or already cancelled). |
| `best_bid()` / `best_ask()` | Best price on each side, or `std::nullopt` if the side is empty. |
| `order_count_at(side, price)` | Number of resting orders at a price level, or `std::nullopt` if there is no such level. |
| `total_quantity_at(side, price)` | Sum of the remaining quantity at a price level, or `std::nullopt`. |

Order IDs are assigned by the book, starting at 1. A `Trade` records the buy order ID, the sell order ID, the quantity and the price.

## Design

### Data structures

```
bids:  std::map<Price, Level, std::greater>   best bid = begin()
asks:  std::map<Price, Level>                 best ask = begin()
ids:   std::unordered_map<OrderId, std::list<Order>::iterator>

Level: std::list<Order>   (FIFO queue, oldest first)
       total quantity at this price
```

- **`std::map` for price levels.** Levels are kept sorted, so the best price is always the first element, and inserting or removing a level is O(log L).
- **`std::list` for the queue at each level.** Insertion at the back keeps arrival order (time priority). Iterators to the other elements stay valid when an element is inserted or erased, which is what makes cancel possible without scanning.
- **`std::unordered_map` from order ID to list iterator.** Given only an ID, the order is found directly, and the iterator allows the erase in O(1).

### Prices are integers

Prices are stored as integers (ticks), not floating point. Prices are compared constantly (finding a level, deciding if two orders cross), and floating point equality is not reliable. Integers also keep `price * quantity` exact.

### Matching

For an incoming order, while there is quantity left and the best price on the opposite side crosses the order's limit:

1. Take the first order of the best level (oldest at the best price).
2. Trade the smaller of the two quantities, at the resting order's price.
3. Reduce both orders. If the resting order is fully filled, remove it, and remove the level if it became empty.

If quantity is left once the loop stops, the order rests in the book at its limit price.

### Invariants

- The book is never crossed: if both sides are non-empty, best bid < best ask.
- No empty price levels exist in the book.
- The total quantity of a level equals the sum of the quantities of its orders.
- Every resting order is in the ID index, and every entry in the ID index is a resting order.

These are checked by assertions in debug builds and by the tests.

### Complexity

`L` is the number of price levels on a side and `T` the number of trades an order generates.

| Operation | Cost |
|---|---|
| `add_limit` | O(log L + T) amortized |
| `cancel` | O(log L) |
| `best_bid`, `best_ask` | O(1) |
| `order_count_at`, `total_quantity_at` | O(log L) |

Cancel finds the order in O(1) through the ID index, but must still locate its price level in the `std::map`.

## Testing

- **Unit tests** (GoogleTest): 39 tests covering matching on both sides, partial fills, FIFO priority within a level, multi-level sweeps, cancel (including after a partial fill), and invalid input.
- **Differential fuzz test**: random orders and cancels are applied to the engine and to a deliberately naive reference model (a plain `std::vector` of orders, scanned linearly). After every operation the trades, cancel results and the state of every price level must match exactly.
- **Sanitizers**: the whole suite runs under AddressSanitizer and UndefinedBehaviorSanitizer.
- **CI** (GitHub Actions): builds and tests with g++ and clang++, with and without sanitizers.

## Performance and version history

Every version is tagged in git (`v1.0`, `v1.1`, ...), so each number below can be reproduced from the exact code that produced it. Design notes for each change (the problem and the measurement that showed it, what changed, the result) are added under `docs/` as the project evolves.

Benchmarks are not in yet. The table will be filled in with measured numbers only.

| Version | Change | `add_limit` (ops/s) | `cancel` (ops/s) |
|---|---|---|---|
| v1.0 | Baseline: `std::map` + `std::list` + `std::unordered_map` | TBD | TBD |

Measurement setup: TBD (CPU, OS, compiler and flags; Release build, no sanitizers).

## Limitations and roadmap

Current limitations:

- Limit orders only (no market, IOC, FOK or iceberg orders)
- Single-threaded, in-memory only
- No self-trade prevention, no order modification (cancel and re-submit instead)

Planned (each step is measured and documented as a new version):

- Benchmarks (throughput and latency per operation)
- Optimizations driven by profiling, validated against the reference model
- A TCP gateway with a binary protocol
- A network thread and a matching thread connected by a lock-free queue