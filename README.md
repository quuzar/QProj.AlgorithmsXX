# AlgorithmsXX

AlgorithmsXX is a lightweight header-only C++23 library providing
standalone implementations of fundamental algorithms for searching,
sorting, and sequence manipulation.

## Features

- C++23
- Header-only architecture
- Generic algorithm interfaces
- Container-independent implementations
- Custom comparators and predicates
- No external runtime dependencies
- Unit and stress testing with Catch2

## Version

Current development version: `v0.1.0`

## Algorithms

### Search

| Algorithm | Status |
|---|---|
| Binary Search | Planned |
| Linear Search | Planned |

### Sequence

| Algorithm | Status |
|---|---|
| Partition | Planned |
| Reverse | Planned |
| Rotate | Planned |

### Sort

| Algorithm | Status |
|---|---|
| Heap Sort | Planned |
| Insertion Sort | Planned |
| Merge Sort | Planned |
| Quick Sort | Planned |
| Selection Sort | Planned |

## Requirements

- C++23 compatible compiler
- CMake 3.25 or newer
- Catch2 3.x for testing

## Build

```sh
cmake -S . -B _build -DBUILD_TESTING=ON
cmake --build _build --config Release
```

Catch2 must be available to CMake when testing is enabled.

## Testing

```sh
ctest --test-dir _build -C Release --output-on-failure
```

## Integration

```cmake
add_subdirectory(AlgorithmsXX)

target_link_libraries(Application PRIVATE
    AlgorithmsXX::AlgorithmsXX
)
```

## Project Scope

Version 0.1.0 focuses on correctness, simplicity, generic
interfaces, and comprehensive testing.

Parallel execution, SIMD implementations, hardware-specific
optimizations, and hybrid algorithms are outside the scope
of the initial version.
