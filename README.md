# Traveling Salesman Problem (TSP)

## Project Overview

This project was developed as part of an academic assignment to solve instances of the **Euclidean Traveling Salesman Problem (TSP)**.

Each instance is provided as an **adjacency matrix** representing a complete weighted graph.  
A solution to the TSP consists of:

- An ordering of the vertices indicating the visiting sequence
- The total cost of the tour, calculated as the sum of the weights between consecutive vertices

The optimal cost for each instance is indicated in the file name (e.g., in `tsp1_253.txt`, the optimal cost is **253**).

This implementation focuses on an **approximation algorithm** based on:

- **Minimum Spanning Tree (MST)** using **Kruskal’s algorithm**
- **Depth-First Search (DFS)** traversal to generate a TSP tour

Execution time and solution cost are measured and reported.

---

## Algorithm Description

The approximation algorithm follows these steps:

1. **Read Input File**
   - Reads an adjacency matrix from a text file.
   - Each line represents the weights between vertices.

2. **Build Edge List**
   - Converts the adjacency matrix into a list of edges.

3. **Sort Edges**
   - Edges are sorted in ascending order by weight.

4. **Minimum Spanning Tree (Kruskal)**
   - Uses the Union-Find data structure to build the MST.

5. **DFS Traversal**
   - Performs a DFS on the MST starting from vertex `0`.
   - The traversal order is used as an approximate TSP path.

6. **Close the Cycle**
   - The starting vertex is added at the end to complete the tour.

7. **Cost Calculation**
   - Computes the total cost of the TSP tour using the original adjacency matrix.

8. **Performance Measurement**
   - Execution time is measured using `std::chrono`.

---

