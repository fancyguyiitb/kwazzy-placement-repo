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
        }

        //count triangles
        // looks specifically for directed 3-cycles: i -> j -> k -> i. Each such cycle is found
        // exactly once per vertex used as the "starting" i (3 vertices in the cycle => counted 3
        // times), since edges only go one way, unlike the undirected version's 6x overcount.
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

        return triangleCount / 3; //each triangle is counted 3 times
    }
};