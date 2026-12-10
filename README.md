# Algorithms in C

Core data structures and algorithms from my Semester III coursework
(BIT201 Data Structures and Algorithms, BIT programme, Tribhuvan
University) — each implemented from scratch in C99, with a guided demo
and an assertion test suite covering every routine.

## What's inside

| Component | Details | Average complexity |
|---|---|---|
| Singly linked list | push front/back, pop front, remove, contains, reverse | O(1) front, O(n) back |
| Stack (array) | push, pop, peek | O(1) |
| Queue (circular array) | enqueue, dequeue, front | O(1) |
| Binary search tree | insert, search, min/max, height, three traversals | O(log n) average |
| Hash table (chaining) | put/get/update, remove, contains | O(1) average |
| Sorting | bubble, insertion, selection, merge, quick | O(n²) / O(n log n) |
| Searching | linear, binary (sorted input) | O(n) / O(log n) |

## Build and run

    make
    ./algorithms        # guided tour of every structure and routine
    ./tests             # assertion suite; exits non-zero on any failure

## Example (from ./algorithms)

    === Binary search tree ===
    in-order:            20 30 40 50 60 70 80
    pre-order:           50 30 20 40 70 60 80
    min / max / height:  20 / 80 / 3

    === Sorting ===
    merge      result:  3 9 10 27 38 43 82  (sorted)

## Code layout

- `list/stack/queue/bst/hashtable/sorting/searching` — one module per
  topic, each with its own header
- `demo.c` — runs every structure and algorithm in sequence
- `test_algorithms.c` — 169 checks: FIFO/LIFO ordering, BST
  in-order sortedness, duplicate handling, hash collisions, every sort
  against a known answer, boundary cases (empty, single element,
  wrap-around queue)

All code is standard C99 with no dependencies.
