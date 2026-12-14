#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // standard undirected-graph DFS, used only to check that every non-isolated vertex is
        // reachable from `start` (a prerequisite for an Eulerian path to exist)
        void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited) {
            visited[node] = true;
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    dfs(neighbor, adj, visited);
                }
            }
        }

        // An undirected graph has an Eulerian path (a walk using every edge exactly once) iff:
        //   1. it has exactly 0 or 2 vertices of odd degree, AND
        //   2. every edge belongs to a single connected component (isolated vertices don't matter)
        bool isEulerianPath(int V, vector<vector<int>>& adj) {
            //calculate the degree of each vertex
            vector<int> degree(V, 0);
            for(int i = 0; i < V; i++) {
                degree[i] = adj[i].size();
            }

            //count the number of vertices with odd degree
            int oddCount = 0;
            for(int i = 0; i < V; i++) {
                if(degree[i] % 2 != 0) {
                    oddCount++;
                }
            }

            //if the number of vertices with odd degree neither 0 nor 2, then the graph doesnt have an Eulerian path
            // (0 odd-degree vertices => an Eulerian CIRCUIT exists, which is also a valid Eulerian path;
            // exactly 2 odd-degree vertices => any Eulerian path must start/end at those two vertices)
            if(oddCount != 0 && oddCount != 2) {
                return false;
            }

            // Find a non-isolated vertex: pick a vertex with degree > 0 to start DFS from. If all vertices are isolated (degree 0), then the graph trivially has an Eulerian path.
            int start = -1;

            for (int i = 0; i < V; i++) {
                if(deree[i] > 0) {
                    start = i;
                    break;
                }
            }

            // No edges means an Eulerian path trivially exists
            if (start == -1)
                return true;

            // Check connectivity: every vertex that actually has an edge must be reachable from any
            // single starting vertex with an edge — isolated (degree 0) vertices are irrelevant to
            // whether the edges themselves form one connected trail
            vector<bool> visited(V, false);
            dfs(start, adj, visited);

            for (int i = 0; i < V; i++) {
                if (degree[i] > 0 && !visited[i]) {
                    return false; //if any node has edges but is not reachable from the starting node, then the graph is not connected and thus cannot have an Eulerian path
                }
            }

            return true;
        }
};