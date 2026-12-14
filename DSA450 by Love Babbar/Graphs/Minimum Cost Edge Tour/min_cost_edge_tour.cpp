#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int minTourCost(int n, vector<vector<int>> &edges) {
        //create adjacency list
        vector<vector<pair<int, int>>> adj(n + 1);
        for(auto &edge : edges) {
            int u = edge[0], v = edge[1], w = edge[2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        //if graph has an euler circuit, then sum of weights of all edges is the answer
        int oddCount = 0;
        for(int i = 1; i <= n; i++) {
            if(adj[i].size() % 2 != 0) {
                oddCount++;
            }
        }
        if(oddCount == 0) {
            int totalWt = 0;
            for(auto &edge : edges) {
                totalWt += edge[2];
            }

            return totalWt;
        }

        
    }
};