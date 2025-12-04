# Maximum Flow Algorithms: Ford-Fulkerson & Edmonds-Karp

C++ implementations of two classic maximum flow algorithms for solving the max-flow/min-cut problem in flow networks.

## Overview

This project implements two fundamental algorithms for computing maximum flow:
- **Ford-Fulkerson Algorithm**: Uses DFS to find augmenting paths
- **Edmonds-Karp Algorithm**: Uses BFS to find shortest augmenting paths (optimal variant of Ford-Fulkerson)

Both algorithms iteratively find augmenting paths and push flow until no path exists from source to sink.

## Algorithms Comparison

| Algorithm | Path Finding | Time Complexity | Notes |
|-----------|-------------|-----------------|-------|
| **Ford-Fulkerson** | DFS (stack-based) | O(E × max_flow) | Can be slow with poor path choices |
| **Edmonds-Karp** | BFS (queue-based) | O(V × E²) | Guaranteed polynomial time |

## Features

- **Maximum Flow Computation**: Find maximum flow from source to sink
- **Residual Graph Management**: Automatic forward and backward edge updates
- **Path Finding**: DFS (Ford-Fulkerson) and BFS (Edmonds-Karp) strategies
- **Bottleneck Detection**: Computes minimum capacity along augmenting paths
- **Identical Test Coverage**: Both algorithms tested on same test suite

## Applications

Maximum flow algorithms solve:
- **Network Flow Problems**: Pipeline capacity, traffic routing
- **Bipartite Matching**: Job assignment, marriage problems
- **Min-Cut Problems**: Network reliability analysis
- **Resource Allocation**: Task scheduling, bandwidth distribution

## Usage Example
```cpp
#include "fordFulkerson.hpp"
#include "edmondsKarp.hpp"
#include <vector>

using namespace std;

// Helper function to add directed edge
void addEdge(vector<vector<int>>& graph, int u, int v, int capacity) {
    graph[u][v] = capacity;
}

int main() {
    int vertices = 6;
    
    // Create adjacency matrix (capacity matrix)
    vector<vector<int>> graph(vertices, vector<int>(vertices, 0));
    
    // Add edges (from, to, capacity)
    addEdge(graph, 0, 1, 16);
    addEdge(graph, 0, 2, 13);
    addEdge(graph, 1, 2, 10);
    addEdge(graph, 1, 3, 12);
    addEdge(graph, 2, 1, 4);
    addEdge(graph, 2, 4, 14);
    addEdge(graph, 3, 2, 9);
    addEdge(graph, 3, 5, 20);
    addEdge(graph, 4, 3, 7);
    addEdge(graph, 4, 5, 4);
    
    int source = 0;
    int sink = 5;
    
    // Using Ford-Fulkerson
    int maxFlow1 = fordFulkerson(graph, source, sink);
    cout << "Ford-Fulkerson Max Flow: " << maxFlow1 << endl;  // 23
    
    // Using Edmonds-Karp (need fresh graph)
    vector<vector<int>> graph2 = graph;
    int maxFlow2 = edmondsKarp(graph2, source, sink);
    cout << "Edmonds-Karp Max Flow: " << maxFlow2 << endl;   // 23
    
    return 0;
}
```

## Graph Representation

Uses **adjacency matrix** representation:
- `graph[u][v]` = capacity of edge from vertex u to vertex v
- `graph[u][v] = 0` means no edge exists
- Matrix size: V × V where V is number of vertices

## Algorithm Details

### Ford-Fulkerson (DFS-based)

**Main Function**: `fordFulkerson(graph, source, sink)`
1. Initialize residual graph as copy of original graph
2. While augmenting path exists (found via DFS):
   - Find path from source to sink
   - Compute bottleneck (minimum capacity along path)
   - Update residual capacities (subtract forward, add backward)
   - Add bottleneck to total flow
3. Return maximum flow

**Path Finding**: `dfs(visited, graph, start, sink, parent)`
- Uses stack-based depth-first search
- Returns bottleneck flow when sink is reached
- Returns 0 if no path exists

### Edmonds-Karp (BFS-based)

**Main Function**: `edmondsKarp(graph, source, sink)`
1. Initialize residual graph as copy of original graph
2. While augmenting path exists (found via BFS):
   - Find shortest path from source to sink
   - Compute bottleneck (minimum capacity along path)
   - Update residual capacities (subtract forward, add backward)
   - Add bottleneck to total flow
3. Return maximum flow

**Path Finding**: `bfs(residual, source, sink, parent)`
- Uses queue-based breadth-first search
- Finds shortest augmenting path (fewest edges)
- Returns bottleneck flow when sink is reached
- Returns 0 if no path exists

### Key Concepts

**Augmenting Path**: Path from source to sink with available capacity  
**Bottleneck**: Minimum capacity along an augmenting path  
**Residual Graph**: Maintains remaining capacities after flow updates  
**Backward Edges**: Allow flow redistribution for optimal solution

## Test Coverage

Comprehensive test suite for both algorithms:

**Basic Tests**:
- Small graphs with various topologies
- Different source/sink vertex positions
- Known maximum flow solutions

**Edge Cases**:
- Source equals sink (flow = 0)
- No edges / disconnected graph (flow = 0)
- No path from source to sink (flow = 0)
- Single edge graph
- Zero capacity edges
- Self-loops (correctly ignored)

**Advanced Tests**:
- Multiple augmenting paths requiring multiple phases
- Bipartite matching problems (unit capacities)
- Residual edge utilization with backward flow
- Min-cut property verification
- Parallel edges (summed capacity in matrix)
- Large capacity values (near INT_MAX)
- Complex 11-vertex network

## Requirements

- Google Test framework for running tests
- Standard library: `<vector>`, `<queue>`, `<stack>`, `<climits>`



## Performance Notes

**Ford-Fulkerson**:
- Can be inefficient with poor path choices
- Time complexity depends on maximum flow value
- Works well on sparse graphs with small capacities

**Edmonds-Karp**:
- Guaranteed polynomial time complexity
- Always finds shortest augmenting path
- More predictable performance
- Recommended for general use

## Limitations

- Adjacency matrix: O(V²) space complexity
- Better suited for dense graphs
- Integer capacities only (can be extended)
- Both algorithms modify input graph
