# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is CSCI 311 Project 3 - a modified Dijkstra's algorithm implementation solving the electric vehicle routing problem. The goal is to find the shortest path between two nodes in a graph, considering vehicle battery charge and charging station availability.

## Build and Test Commands

**Build the project:**
```bash
make
```
This compiles `project_3.cpp` using `g++ project_3.cpp -Wall -g -o project_3`

**Run with a test case:**
```bash
./project_3 < tests/test_01.in
```

**Compare output with expected:**
```bash
./project_3 < tests/test_01.in | diff - tests/test_01.out
```

**Run all tests:** There's no automated test runner. Tests are in `tests/` with `.in` (input) and `.out` (expected output) files numbered from 01-49.

## Code Structure Constraints

**CRITICAL:** This project uses a strict skeleton file structure with designated sections:
- **SECTION A (lines 20-31):** Header files and namespace declarations only
- **SECTION B (lines 39-245):** All class definitions (`Node`, `CompareNodes`, `Graph`)
- **SECTION C (lines 254-302):** Main function only
- **DO NOT modify code outside these sections** - the file has control headers/footers that must remain unchanged

## Algorithm Architecture

### Core Classes

**Node class** (project_3.cpp:41-68):
- Represents both graph vertices and priority queue entries
- Key fields:
  - `id`: Node identifier
  - `adjacent`: Vector of (neighbor_id, edge_weight) pairs
  - `remaining_charge`: Battery charge at this node
  - `distance`: Total path distance from start
  - `path`: Vector of node IDs representing the path taken
  - `charging`: Boolean indicating if node has a charging station

**Graph class** (project_3.cpp:81-243):
- Contains vector of all nodes
- Methods:
  - `verifyPath()`: Validates if a given path is feasible with battery constraints
  - `shortestPath()`: Modified Dijkstra's algorithm returning shortest feasible path

### Modified Dijkstra's Algorithm

The algorithm extends classical Dijkstra's to handle battery constraints:

1. **State representation:** Each priority queue entry tracks (node_id, distance, remaining_charge, path_history)
2. **Priority queue:** Uses max-heap with custom comparator (CompareNodes) - larger distances have lower priority, ties broken by path length
3. **Relaxation logic:** A node can be re-added to the queue if:
   - New distance is shorter, OR
   - New remaining charge is greater (enables reaching more neighbors)
4. **Charging stations:** When visiting a node with `charging=true`, battery recharges to `max_charge`
5. **Path tracking:** Each queue entry maintains full path history for output

### Input Format

Line 1: `n m c i` (node count, edge count, max charge, initial charge)
Line 2: `start end` (start and end node IDs)
Lines 3 to n+2: `v s` (node ID, has_charging_station)
Lines n+3 to n+m+2: `u v d` (edge endpoints and distance)

### Output Format

Success case:
```
Verify Path: 1
distance: start charging_node1 charging_node2 ... end
```

Failure case:
```
No suitable path from start to end exists
```

**Tie-breaking rule:** Among paths with equal distance, select the one with the smallest sum of node IDs (incorrect in current implementation - see known issues).

## Known Issues in Current Implementation

1. **Output format bug:** The format string should be `distance: node1 node2...` but current code prints `distance node1 node2...` (missing colon after distance)
2. **Tie-breaking logic:** Project instructions require breaking ties by sum of node IDs (ascending order), but current implementation uses path length
3. **Priority queue logic:** The CompareNodes comparator returns inverted boolean (creates max-heap when min-heap is needed for Dijkstra's)
4. **Path tracking:** The `path` vector doesn't include the start node initially, causing issues in path reconstruction
5. **VerifyPath implementation:** Has an off-by-one error - iterates to `path.size()` but accesses `path[i+1]`

## Project Requirements

- Must start with the provided skeleton file
- Code only in designated sections (A, B, C)
- Implement `verifyPath()` function with signature: `bool verifyPath(vector<int> path, int initial_charge, int max_charge)`
- Submission to both inginious and Canvas
- Worth 100 pts: 30 pts Dijkstra's, 50 pts test cases, 10 pts verifyPath, 10 pts style
