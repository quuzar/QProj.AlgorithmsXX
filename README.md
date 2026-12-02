# AlgorithmsXX

AlgorithmsXX is a lightweight, header-only C++23 library providing
standalone implementations of fundamental algorithms for searching,
sorting, sequence manipulation, and functional data processing.

## Version

`v0.1.0` — First stable version.

## Features

- C++23
- Header-only architecture
- Container-independent algorithm interfaces
- Custom comparators, predicates, and transformation functions
- Support for standard and compatible custom iterators
- Support for move-only types where applicable
- No external runtime dependencies
- Automated dependency management for testing
- Comprehensive unit and stress tests

## Algorithms

### Search

| Algorithm | Time complexity | Auxiliary space |
|---|---|---|
| Linear Search | O(n) | O(1) |
| Binary Search | O(log n) | O(1) |

### Sequence

| Algorithm | Time complexity | Auxiliary space |
|---|---|---|
| Partition | O(n) | O(1) |
| Reverse | O(n) | O(1) |
| Rotate | O(n) | O(1) |
| Fill | O(n) | O(1) |
| Copy | O(n) | O(1) |
| Move | O(n) | O(1) |

### Sort

| Algorithm | Best | Average | Worst | Auxiliary space | Stable |
|---|---|---|---|---|---|
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) | No |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Quick Sort | O(n) | O(n log n) | O(n²) | O(log n) | No |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes |

### Functional

| Algorithm | Description | Time complexity |
|---|---|---|
| ForEach | Applies an operation to each element | O(n) |
| Map | Transforms elements into an output range | O(n) |
| Reduce | Performs a sequential left fold | O(n) |
| Filter | Copies elements satisfying a predicate | O(n) |

Complexity estimates assume constant-time iterator operations,
comparisons, assignments, and user-provided operations.

## Project Structure

```text
AlgorithmsXX/
├── include/
│   ├── search/
│   │   ├── BinarySearch.hpp
│   │   └── LinearSearch.hpp
│   ├── sequence/
│   │   ├── Copy.hpp
│   │   ├── Fill.hpp
│   │   ├── Move.hpp
│   │   ├── Partition.hpp
│   │   ├── Reverse.hpp
│   │   └── Rotate.hpp
│   ├── sort/
│   │   ├── InsertionSort.hpp
│   │   ├── MergeSort.hpp
│   │   ├── QuickSort.hpp
│   │   └── SelectionSort.hpp
│   └── functional/
│       ├── Filter.hpp
│       ├── ForEach.hpp
│       ├── Map.hpp
│       └── Reduce.hpp
├── tests/
│   ├── search/
│   ├── sequence/
│   ├── sort/
│   ├── functional/
│   ├── initialization.cpp
│   └── CMakeLists.txt
├── CMakeLists.txt
├── .gitignore
├── .gitattributes
└── README.md
```

## Usage

All algorithms are available in the `QProj::Algorithms` namespace.

### Searching

```cpp
#include <search/LinearSearch.hpp>
#include <search/BinarySearch.hpp>
#include <array>

std::array<int, 5> data{1, 2, 3, 4, 5};

auto linear = QProj::Algorithms::linear_search(
    data.begin(), data.end(), 3
);

auto binary = QProj::Algorithms::binary_search(
    data.begin(), data.end(), 4
);
```

### Sorting

```cpp
#include <sort/QuickSort.hpp>
#include <array>

std::array<int, 5> data{5, 2, 4, 1, 3};

QProj::Algorithms::quick_sort(data.begin(), data.end());
```

Custom three-way comparators are also supported:

```cpp
QProj::Algorithms::quick_sort(
    data.begin(),
    data.end(),
    [](const int& lhs, const int& rhs) {
        return (lhs < rhs) - (lhs > rhs);
    }
);
```

### Sequence Manipulation

```cpp
#include <sequence/Fill.hpp>
#include <sequence/Reverse.hpp>
#include <sequence/Rotate.hpp>
#include <array>

std::array<int, 5> data{1, 2, 3, 4, 5};

QProj::Algorithms::reverse(data.begin(), data.end());

QProj::Algorithms::rotate(
    data.begin(), data.begin() + 2, data.end()
);

QProj::Algorithms::fill(data.begin(), data.end(), 0);
```

### Functional Operations

```cpp
#include <functional/ForEach.hpp>
#include <functional/Map.hpp>
#include <functional/Reduce.hpp>
#include <functional/Filter.hpp>
#include <array>

std::array<int, 5> input{1, 2, 3, 4, 5};
std::array<int, 5> output{};

QProj::Algorithms::for_each(
    input.begin(),
    input.end(),
    [](int& value) {
        value *= 2;
    }
);

QProj::Algorithms::map(
    input.begin(),
    input.end(),
    output.begin(),
    [](int& value) {
        return value + 1;
    }
);

auto sum = QProj::Algorithms::reduce(
    input.begin(), input.end(), 0
);

auto result = QProj::Algorithms::filter(
    input.begin(),
    input.end(),
    output.begin(),
    [](const int& value) {
        return value > 5;
    }
);
```

## Contracts

Algorithms operate on valid half-open ranges `[begin, end)`.

The caller is responsible for:

- Providing valid and compatible iterators.
- Providing sufficient output range capacity.
- Respecting input and output range overlap restrictions.
- Providing valid callable objects.
- Providing consistent comparison operations.
- Providing sorted input for binary search.
- Ensuring that element types support the required operations.

Three-way comparators return a negative value, zero, or a positive
value to indicate relative ordering.

Linear search uses an equality predicate rather than a three-way
comparator.

Binary search returns an arbitrary matching element when duplicates
are present.

Invalid ranges and other contract violations are not checked at runtime.

## Requirements

- C++23 compatible compiler
- CMake 3.25 or newer
- Git for automatic test dependency retrieval

Supported development toolchains:

- MSVC
- Clang / clang-cl
- GCC

Catch2 is required only for testing and is automatically retrieved
through CMake FetchContent.

## Build

Configure and build the project:

```sh
cmake -S . -B _build -DCMAKE_BUILD_TYPE=Release
cmake --build _build --config Release
```

To disable tests:

```sh
cmake -S . -B _build -DALGORITHMSXX_BUILD_TESTS=OFF
```

## Testing

Run the complete test suite:

```sh
ctest --test-dir _build -C Release --output-on-failure
```

The test suite includes:

- Basic functionality tests
- Empty and singleton ranges
- Boundary condition tests
- Custom comparison and transformation functions
- Custom and move-only types
- Iterator compatibility tests
- Exhaustive small-range testing
- Randomized stress testing
- Large-scale sequence testing
- Reference comparisons against standard library algorithms

### Test Coverage

| Category | Algorithms | Test cases |
|---|---:|---:|
| Search | 2 | 24 |
| Sequence | 6 | 57 |
| Sort | 4 | 50 |
| Functional | 4 | 40 |
| Initialization | — | 1 |
| Total | 16 | 172 |

## Integration

AlgorithmsXX can be integrated into an existing CMake project:

```cmake
add_subdirectory(AlgorithmsXX)

target_link_libraries(Application PRIVATE
    AlgorithmsXX::AlgorithmsXX
)
```

Tests are disabled by default when AlgorithmsXX is included as
a subproject.

The library can also be used directly by adding its `include/`
directory to the compiler's include paths.

## Current Limitations

Version 0.1.0 focuses on correctness and straightforward algorithm
implementations.

The following features are outside the scope of the initial release:

- Parallel execution
- SIMD optimizations
- Hardware-specific implementations
- Hybrid sorting algorithms
- Execution policies
- Allocator customization
- General proxy iterator support
- Strong exception safety guarantees for modifying algorithms

## Development

Future versions will focus on expanding the algorithm collection,
improving performance, extending iterator compatibility, and
integrating with other ProjectOnXX libraries.
