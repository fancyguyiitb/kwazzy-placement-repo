#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    //determine if given unidrected graph can be colored using max m colors so no adjacent vertices of graph are colored with same color
    bool graphColoring(int v, vector<vector<int>> &edges, int m) {
        vector<vector<int>> adj(v);
        for(auto edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        vector<int> color(v, 0);
        return solveRec(0, adj, color, m, v);
    }

    bool solveRec(int node, vector<vector<int>> &adj, vector<int> &color, int m, int v) {
        if(node == v) 
            return true;

        for(int col = 1; col <= m; col++) {
            if(isSafe(node, adj, color, col)) {
                color[node] = col;
                if(solveRec(node + 1, adj, color, m, v)) 
                    return true;
                color[node] = 0;
            }
        }
        return false;
    }

    bool isSafe(int currNode, vector<vector<int>> &adj, vector<int> &color, int col) {
        for(auto it : adj[currNode]) {
            if(color[it] == col) 
                return false; //any adjacent node should not have same color as current node
        }
        return true;
    }
};