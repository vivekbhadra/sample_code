# C++ Vector Operations

This folder contains a collection of C++ programs demonstrating different approaches to copying and exchanging the contents of `std::vector`.

## Examples

| Filename | Description |
|---|---|
| `01_vector_element_copy.cpp` | Copies individual elements using a range-based for loop. |
| `02_vector_copy_using_algorithm.cpp` | Copies elements using `std::copy()`, `std::back_inserter()` and `reserve()`. |
| `03_vector_copy_using_resize.cpp` | Copies elements using `std::copy()` and `resize()`. |
| `04_vector_exchange_using_copy.cpp` | Exchanges vectors using copy construction and copy assignment. |
| `05_vector_exchange_using_swap.cpp` | Exchanges vectors using `std::vector::swap()`. |

## Learning objectives

- Copying elements between vectors.
- Understanding the difference between `reserve()` and `resize()`.
- Using standard library algorithms and iterator adapters.
- Understanding vector copy construction and copy assignment.
- Exchanging vector contents without copying individual elements.
- Understanding the memory and performance implications of each approach.

## Time complexity

| Operation | Time complexity |
|---|---|
| Element-by-element copying | O(n) |
| Copying using `std::copy()` | O(n) |
| Exchanging vectors using copying | O(n + m) |
| Exchanging vectors using `swap()` | O(1) |

Here, `n` and `m` represent the number of elements in the respective vectors.

## Compilation

All examples require C++11 or later. Each source file is a standalone program and must be compiled separately.

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -g 01_vector_element_copy.cpp -o vector_element_copy

g++ -std=c++11 -Wall -Wextra -Wpedantic -g 02_vector_copy_using_algorithm.cpp -o vector_copy_using_algorithm

g++ -std=c++11 -Wall -Wextra -Wpedantic -g 03_vector_copy_using_resize.cpp -o vector_copy_using_resize

g++ -std=c++11 -Wall -Wextra -Wpedantic -g 04_vector_exchange_using_copy.cpp -o vector_exchange_using_copy

g++ -std=c++11 -Wall -Wextra -Wpedantic -g 05_vector_exchange_using_swap.cpp -o vector_exchange_using_swap
```

The `-g` option generates debugging information.

## Execution

```bash
./vector_element_copy
./vector_copy_using_algorithm
./vector_copy_using_resize
./vector_exchange_using_copy
./vector_exchange_using_swap
```

The programs intentionally contain no console output. Use a debugger to inspect the contents, size and capacity of the vectors before and after each operation.
