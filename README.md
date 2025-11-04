# MyVector - Custom C++ Vector Implementation

A complete, STL-compatible implementation of `std::vector` written from scratch in modern C++.

## 🚀 Features

- **Full STL Compatibility** - Implements the complete `std::vector` interface
- **Modern C++17** - Utilizes move semantics, perfect forwarding, and RAII
- **Exception Safety** - Strong exception guarantee for most operations
- **Performance Optimized** - Custom memory management with growth strategy
- **Comprehensive Testing** - Extensive test coverage for all functionality
- **Header-Only** - Easy integration into any project

## 📋 Implemented Functionality

### Constructors & Assignment
- Default, copy, move constructors
- Initializer list constructor
- Fill constructor (`MyVector(n, value)`)
- Copy and move assignment operators

### Element Access
- `operator[]`, `at()`, `front()`, `back()`, `data()`
- Bounds checking with `std::out_of_range` exceptions

### Iterators
- Random access iterators (`begin()`, `end()`, `cbegin()`, `cend()`)
- Reverse iterators (`rbegin()`, `rend()`, `crbegin()`, `crend()`)
- Full iterator trait support

### Capacity
- `size()`, `capacity()`, `empty()`, `max_size()`
- `reserve()`, `shrink_to_fit()`, `resize()`

### Modifiers
- `push_back()`, `pop_back()`, `emplace_back()`
- `insert()`, `emplace()`, `clear()`, `swap()`
- Perfect forwarding for `emplace` operations

### Comparison Operators
- Full set of comparison operators (`==`, `!=`, `<`, `<=`, `>`, `>=`)
- Lexicographical comparison support