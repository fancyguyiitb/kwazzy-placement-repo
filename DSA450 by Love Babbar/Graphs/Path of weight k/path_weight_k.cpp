#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    bool pathMoreThanK(int V, vector<vector<int>>& edges, int k) {
        //create adjacency list
        vector<vector<pair<int, int>>> adj(V);
        for (auto edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        vector<bool> visited(V, false);

        return solveRec(0, k, adj, visited);
    }

    bool solveRec(int node, int k, vector<vector<pair<int, int>>> &adj, vector<bool> &vis) {
        if(k <= 0)
            return true;
        vis[node] = true;

        for(auto nbr : adj[node]) {
            int nextNode = nbr.first;
            int edgeWeight = nbr.second;

            if(!vis[nextNode]) {
                if(edgeWeight >= k) {
                    return true;
                }

                if(solveRec(nextNode, k - edgeWeight, adj, vis)) {
                    return true;
                }
            }
        }
        //backtrack and mark the node as unvisited for other paths
        vis[node] = false;
        return false;
    }
};