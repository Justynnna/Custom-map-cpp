# Custom Map Implementation in C++ (Linked List & Proxy Pattern)

A lightweight, header-only template implementation of an associative `Map` container in C++. This project demonstrates manual memory management, custom iterators, and the **Proxy Design Pattern** to handle custom behavior for the subscript operator `[]`.

## Key Features
* **Template-Driven**: Supports any data types for Keys (`K`) and Values (`V`).
* **Proxy Pattern**: Uses a helper `Proxy` class to distinguish between reading from and writing to the map using `operator[]`.
* **Memory Safe**: Implements custom destructor and strictly enforces the *Rule of Three* by disabling copying to prevent double-free dangling pointer bugs.
* **Custom Forward Iterator**: Allows standard modern C++ range-based loops and sequential traversal.

## Design Highlights: The Proxy Pattern
In standard C++, `std::map::operator[]` automatically inserts a default-constructed element if the key is not found. To avoid this overhead or control this behavior, this implementation uses an intermediate `Proxy` class:

```cpp
// Writing triggers Proxy::operator=(const V&) -> calls Map::set_value()
my_map["Alice"] = 25; 

// Reading triggers Proxy::operator V() -> returns default value if not found without altering the map
int age = my_map["Alice"]; 
```

## Project Structure
* `mymap.h` - Core architecture containing `Node`, `Map`, and `Proxy` template classes.
* `main.cpp` - Automated unit tests using `cassert` to verify functionality.

## How to Run

Compile and execute the test suite using any standard C++11 (or newer) compliant compiler:

```bash
# Compile
g++ -std=c++11 main.cpp -o map_tests

# Run
./map_tests
```