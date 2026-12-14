#include <bits/stdc++.h>
class Solution {

    void dfs(int node, vector<int>& visited,
             vector<vector<pair<int, int>>>& adj, stack<int>& topo) {
        visited[node] = 1;

        for (auto [neighbor, weight] : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, visited, adj, topo);
            }
        }

        topo.push(node);
    }

  public:
    vector<int> shortestPath(int V, vector<vector<int>>& edges) {
        // create adjacency list, directed graph
        vector<vector<pair<int, int>>> adj(V);
        for(int i=0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            int w = edges[i][2];
            adj[u].push_back({v, w});
        }
        
        //find topological sort, it will help us to find the shortest path from src to dest
        //topological sort is a linear ordering of vertices such that for every directed edge u -> v, u comes before v in the ordering.
        stack<int> topo;
        vector<int> visited(V, 0);

        for (int node = 0; node < V; node++) {
            if (!visited[node]) {
                dfs(node, visited, adj, topo);
            }
        }

        //create a distance array and initialize it with a large value
        vector<int> dist(V, INT_MAX);
        int src = 0;
        dist[src] = 0;

        while (!topo.empty()) {
            int node = topo.top();
            topo.pop();

            if(dist[node] == INT_MAX) {
                continue;
            }

            for (auto [neighbor, weight] : adj[node]) {
                dist[neighbor] = min(dist[neighbor], dist[node] + weight);
            }
        }

        for (int& distance : dist) {
            if (distance == INT_MAX) {
                distance = -1;
            }
        }

        return dist;
    }
};
