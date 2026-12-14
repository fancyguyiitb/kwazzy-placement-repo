#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int vertexCover(vector<vector<int>> &edges) {
        //count number of vertices
        int n = 0;
        unordered_set<int> vertices;
        for (auto &edge : edges) {
            vertices.insert(edge[0]);
            vertices.insert(edge[1]);
        }
        n = vertices.size();

        if(n == 0)
            return 0;

        vector<vector<int>> adj(n + 1);
        for(auto &edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        
    }
};