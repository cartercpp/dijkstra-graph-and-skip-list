# Dijkstra Graph and Skip List

From-scratch implementations of a weighted graph with Dijkstra’s algorithm and a skip list, written in modern C++.

## Contents

### `dijkstra_graph.hpp`
- Template-based weighted directed graph
- Dijkstra’s shortest path algorithm
- Returns both the path and the total cost

### `skip_list.hpp`
- Template-based skip list
- Probabilistic multi-level linked structure
- Supports insertion, search, and removal

## Features

- Header-only
- Pure C++ (no external libraries)
- Fully templated

## Usage

```cpp
#include "dijkstra_graph.hpp"
#include "skip_list.hpp"

// Dijkstra
dijkstra_graph<std::string, int> g{
    {"A", "B", 4},
    {"A", "C", 2},
    {"B", "C", 1},
    {"C", "D", 5}
};

auto [path, cost] = g.shortest_path("A", "D");

// Skip list
skip_list<int> list{10, 20, 5, 15};
```

Both headers can be included independently.
