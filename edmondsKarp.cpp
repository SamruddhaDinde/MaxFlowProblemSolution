#include <vector>
#include <queue>
#include <climits>
using namespace std;


int bfs(vector<vector<int>>& residual, int source, int sink, vector<int>& parent) {
    int n = residual.size();
    fill(parent.begin(), parent.end(), -1);

    queue<int> q;
    q.push(source);
    parent[source] = -1;

   
    vector<bool> visited(n, false);
    visited[source] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

      
        for (int v = 0; v < n; v++) {
          
            if (!visited[v] && residual[u][v] > 0) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);

            
                if (v == sink) {
                  
                    int bottleneck = INT_MAX;
                    int x = sink;
                    while (x != source) {
                        int p = parent[x];
                        bottleneck = min(bottleneck, residual[p][x]);
                        x = p;
                    }
                    return bottleneck;
                }
            }
        }
    }

     
    return 0;
}


int edmondsKarp(vector<vector<int>>& graph, int source, int sink) {
    int n = graph.size();

    vector<vector<int>> residual = graph;

    int maxm = 0;
    vector<int> parent(n, -1);

  
    while (true) {
        int bottleneck = bfs(residual, source, sink, parent);
        if (bottleneck == 0) break;  
        maxm += bottleneck;

       
        int u = sink;
        while (u != source) {
            int v = parent[u];
          
            residual[v][u] -= bottleneck;
           
            residual[u][v] += bottleneck;
            u = v;
        }
    }

    return maxm;
}

//Test Push