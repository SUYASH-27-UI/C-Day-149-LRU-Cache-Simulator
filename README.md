# C-Day-149-LRU-Cache-Simulator
# C Day 149 – LRU Cache Simulator

## Description
A C program that simulates a Least Recently Used (LRU) cache using a doubly linked list.

## Features
- Insert cache entries.
- Update existing entries.
- Retrieve values.
- Detect cache hits and misses.
- Remove the least recently used entry when full.
- Display cache order.

## Technologies
- C Programming
- Structures
- Doubly Linked Lists
- Pointers
- Dynamic Memory Allocation

## Cache Capacity
5 entries.

## How to Compile
```bash
gcc lru_cache.c -o lru_cache
```

## How to Run
```bash
./lru_cache
```

On Windows:
```bash
lru_cache.exe
```

## Learning Outcomes
- LRU cache algorithm
- Doubly linked list operations
- Cache eviction
- Dynamic memory management

## Complexity
This educational implementation uses O(n) lookup and O(1) list updates once a node is found.

## Limitation
Cache entries are stored in memory and are not persistent.
