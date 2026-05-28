# Kahn's Algorithm for Topological Sorting

## Overview
Implementation of Kahn's BFS-based Topological Sorting Algorithm using Queue in C.

## Features
- Cycle detection
- Queue-based processing
- Time Complexity: O(V + E)
- Supports DAG traversal

## Technologies
- C (C99)
- GCC Compiler
- VS Code

## How to Run
```bash
gcc khan.c -o khan
./khan
```

## Sample Input

```text
6 
6
5 2
5 0
4 0
4 1
2 3
3 1
```