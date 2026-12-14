# Cycle Detection in Graphs

This folder contains implementations and explanations for detecting cycles in graphs. Cycle detection is a fundamental graph problem and is usually solved differently for directed and undirected graphs.

## Topics Covered

- Cycle detection in undirected graphs using DFS
- Cycle detection in directed graphs using DFS and recursion states
- Cycle detection in directed graphs using Kahn's algorithm
- Graph traversal concepts used in cycle checks

## 1. Cycle Detection in Undirected Graph

An undirected graph contains a cycle if there is a back edge from a node to an already visited node that is not its parent.

### Approach
Use DFS traversal and keep track of the parent of each node.

- Traverse each node
- If an adjacent node is already visited and not equal to the parent, a cycle is present

### Why it works
In an undirected graph, the only way to revisit a node without using the current edge is through a cycle.

### Time Complexity
- O(V + E)

### Space Complexity
- O(V)

## 2. Cycle Detection in Directed Graph (DFS)

A directed graph has a cycle if a node is encountered while it is still in the current DFS recursion stack.

### Approach
Use DFS with a state array:

- 0 = unvisited
- 1 = visiting
- 2 = visited

If an adjacent node is in the visiting state, then a cycle exists.

### Why it works
A directed cycle means a path returns to a node that is still being explored in the current traversal path.

### Time Complexity
- O(V + E)

### Space Complexity
- O(V)

## 3. Cycle Detection in Directed Graph (Kahn's Algorithm)

This method detects whether a directed graph has a cycle by checking if a topological ordering can be formed.

### Approach
- Compute the indegree of every node
- Push all nodes with indegree 0 into a queue
- Process nodes and reduce indegrees of their neighbors
- If fewer than V nodes are processed, the graph contains a cycle

### Time Complexity
- O(V + E)

### Space Complexity
- O(V)

## Important Comparison

- Undirected graph: DFS with parent tracking
- Directed graph: DFS with visiting state, or Kahn's algorithm
- DFS is usually the simplest direct method for cycle detection
- Kahn's algorithm is especially useful when a topological sort is also required

## Applications

Cycle detection is used in:

- Dependency analysis
- Deadlock detection
- Scheduling problems
- Network validation
- Graph algorithms and competitive programming

## Summary

Cycle detection is essential in graph processing. The choice of algorithm depends on whether the graph is directed or undirected, but all standard solutions are linear in the size of the graph.
