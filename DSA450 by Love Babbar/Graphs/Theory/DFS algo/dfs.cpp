#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    vector<int> dfs(vector<vector<int>> &adj) {
        // traverse all componenets of the graph
        int n = adj.size();
        vector<int> dfsTraversal;
        map<int, bool> visited;
        for (int i = 0; i < n; i++) {
            //if not visited, then only call dfs for that node
            if (!visited[i]) 
                dfsHelper(i, adj, visited, dfsTraversal);
        }
        return dfsTraversal;
    }

    void dfsHelper(int node, vector<vector<int>> &adj, map<int, bool> &visited, vector<int> &dfsTraversal) {
        // mark the current node as visited and add it to the dfs traversal
        visited[node] = true;
        dfsTraversal.push_back(node);

        // traverse all the adjacent nodes of the current node
        for(auto neighbor : adj[node]) {
            if(!visited[neighbor]) {
                dfsHelper(neighbor, adj, visited, dfsTraversal);
            }
        }
    }
};