# Rwanda Road Network Management System

A C++ console application for the **Ministry of Infrastructure** to manage cities and the roads (with budgets) that connect Rwanda's capital to its secondary cities.

## Overview

The program stores cities and the roads between them, along with the budget allocated to each road. Roads are modelled as an **undirected graph** using adjacency matrices.

### Data model

| Structure | Type | Description |
|-----------|------|-------------|
| `cities`  | `vector<string>` | City names, shown to the user with index `1..N` |
| `roads`   | `vector<vector<int>>` | NxN adjacency matrix — `1` = road exists, `0` = no road |
| `budget`  | `vector<vector<double>>` | NxN adjacency matrix — budget per road, in **Billion RWF** |

### Rules enforced

1. A city can be recorded only once (no duplicate names).
2. A budget can only be added if a road already exists between the two cities.

## Features

The menu offers the following operations:

1. Add new city(ies)
2. Add roads between cities
3. Add the budget for roads
4. Edit a city
5. Search for a city using its index
6. Display cities
7. Display roads (adjacency matrix)
8. Display all recorded data on the console
9. Exit

## Persistence

Data is saved automatically to plain-text files in the working directory:

- **`cities.txt`** — columns: `Index  City_Name`
- **`roads.txt`** — columns: `Nbr  Road  Budget` (each road listed once)

## Build & Run

The program is a single source file with no external dependencies (C++ standard library only).

```sh
# Compile
g++ -o infrastructure infrastructure.cpp

# Run
./infrastructure        # Windows: infrastructure.exe
```

## Requirements

- A C++ compiler supporting C++98 or later (e.g. `g++`, `clang++`, MSVC)
