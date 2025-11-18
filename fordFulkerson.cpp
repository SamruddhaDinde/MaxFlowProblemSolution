#include <vector>
#include <queue>
#include <stack>
#include <climits>
using namespace std;

int dfs(vector<bool>& visited,vector<vector<int>>& graph, int start, int sink, vector<int>& parent){
    stack<int> s;
    s.push(start);
    visited[start] = true;
    parent[start] = -1;

    while (!s.empty()){
        int u = s.top();
        s.pop();

        for (int v = 0; v < graph.size(); v ++ ){
        if(graph[u][v] > 0 && !visited[v]){
            visited[v] = true;
            parent[v] = u;

            if(v == sink){
                int minflow = INT_MAX;
                int x = sink;
                while(x != start){
                    int y = parent[x];
                    minflow = min(minflow, graph[y][x]);
                    x = y;
                }

            return minflow;
            }
            s.push(v);

            
        }
    }
    }

   return 0;
}

int fordFulkerson(vector<vector<int>>& graph, int start, int sink){

    int flow = 0;
   // int visitedOrder = 1;
    vector<vector<int>> resGraph = graph;
    int n = graph.size();
    int maxflow= 0;
  // vector<bool> visited(n, false);

    while (true){
        vector<int> parent(graph.size(), -1);
        vector<bool> visited(n, false);
        int flow = dfs(visited, resGraph, start, sink, parent);

        maxflow += flow;
            if (flow == 0){
                break;
            }
        int u  = sink;
            while (u != start){
                int v = parent[u];
                resGraph[u][v] += flow;
                resGraph[v][u] -= flow;
                u = v;
            }
    }
    return maxflow;
}