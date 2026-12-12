
# Campus Route Network - Assignment 2

## Team Members

- [essam jradat ]

## Project Description

This project implements two graph algorithms for an
undirected weighted campus network:

- Prim's algorithm for Minimum Spanning Tree (MST).
- Dijkstra's algorithm for the shortest path.

## Development Environment

- Language: C++17
- Compiler: GCC 16.2.0
- Operating System: Windows
- IDE: Visual Studio Code
- Testing Framework: doctest 2.5.0

## Project Files

- Graph.h: Graph and result structures.
- Algorithms.h: Algorithm declarations.
- Algorithms.cpp: Prim and Dijkstra implementations.
- main.cpp: Input and output.
- tests.cpp: Automated tests and exhaustive checker.
- doctest.h: Testing framework.
- testdata/sample.in: Sample input.
- testdata/sample.out: Expected sample output.

## Build and Run

Build the main program:

    g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o campus.exe

Run the main program:

    .\campus.exe

Build the test program:

    g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests.exe

Run the tests:

    .\tests.exe

## Testing

The tests cover:

1. Sample graph.
2. Single vertex graph.
3. Disconnected graph with no path.
4. Disconnected graph with an existing path.
5. Multiple optimal solutions.
6. Indirect shortest path.

Separate legality and optimality checks are included.

An independent exhaustive checker verifies Dijkstra
by examining all simple paths in small graphs.

## Test Results

- Test cases: 9 passed, 0 failed.
- Assertions: 335 passed, 0 failed.
- Status: SUCCESS.


## Run Sample Input

    Get-Content testdata/sample.in | .\campus.exe
