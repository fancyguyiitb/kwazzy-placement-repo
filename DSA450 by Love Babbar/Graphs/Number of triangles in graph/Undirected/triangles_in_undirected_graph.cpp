#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int countTriangles(int n, vector<vector<int>> &edges) {
        //create adjacency list
        vector<vector<int>> adj(n + 1);
        for(auto &edge : edges) {
            int u = edge[0], v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u); // For undirected graph, add both directions
        }

        //count triangles
        // for every ordered triple (i, j, k) with i-j, j-k edges, check whether k-i closes the
        // triangle. Each undirected triangle {a,b,c} gets found once for every (starting vertex,
        // traversal direction) combination: 3 choices of starting vertex x 2 directions = 6 times.
        int triangleCount = 0;
        for(int i = 1; i <= n; i++) {
            for(int j : adj[i]) {
                for(int k : adj[j]) {
                    if(find(adj[k].begin(), adj[k].end(), i) != adj[k].end()) {
                        triangleCount++;
                    }
                }
            }
        }

        return triangleCount / 6; //each triangle is counted 6 times
    }
};