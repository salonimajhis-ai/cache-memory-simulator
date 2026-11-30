# Cache Memory Simulator

## Overview

A configurable set-associative cache memory simulator developed in C. The simulator processes memory access traces and implements the Least Recently Used (LRU) replacement algorithm to analyze cache performance.

## Features

- Configurable cache size, associativity, and block size
- Least Recently Used (LRU) replacement algorithm
- Cache hit, cold miss, and conflict miss tracking
- Memory address decomposition and tag extraction
- Dynamic memory allocation and deallocation
- Memory trace file processing
- Input validation and error handling

## Technologies Used

- C
- GCC
- Makefile
- Linux/Unix
- Git and GitHub

## Project Structure

    cache-memory-simulator/
    ├── src/
    │   ├── cache.c
    │   └── main.c
    ├── include/
    │   └── cache.h
    ├── Makefile
    └── README.md

## Compilation

    make

## Usage

    ./cache_app <set_count> <associativity> <block_size> <tracefile>

## Technical Concepts

- Computer architecture
- Cache memory organization
- Memory management
- Replacement algorithms
- Structures and pointers
- File processing
- Systems programming

## Academic Context

Developed as part of COMPSCI 230: Systems Programming at the University of Massachusetts Amherst.

## Author

Saloni Majhi
Computer Science, University of Massachusetts Amherst
