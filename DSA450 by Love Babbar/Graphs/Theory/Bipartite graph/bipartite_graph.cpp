#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    bool isBipartite(int V, vector<vector<int>> &edges) {
        // Code here
        return mCol(V, edges, 2);
    }
    int mCol(int V, vector<vector<int>> &edges, int m) {
        //create adj list
        vector<vector<int>> adj(V);
        for (auto edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> color(V, 0);
        return solveRec(0, adj, V, m, color);
    }

    bool solveRec(int node, vector<vector<int>>& adj, int V, int m, vector<int>& color) {
        if(node == V) {
            return true;
        }

        for(int col = 1; col <= m; col++) {
            if(isSafe(node, adj, color, col)) {
                //color the node
                color[node] = col;

                //recursive call
                if(solveRec(node + 1, adj, V, m, color))
                    return true;

                //backtrack
                color[node] = 0;
            }
        }

        return false;
    }

    bool isSafe(int node, vector<vector<int>>& adj, vector<int>& color, int col) {
        for(auto it : adj[node]) {
            if(color[it] == col)
                return false;
        }
        return true;
    }
};