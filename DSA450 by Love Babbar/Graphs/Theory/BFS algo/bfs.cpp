#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    vector<int> bfs(vector<vector<int>> &adj) {
        // traverse all componenets of the graph
        int n = adj.size();
        vector<int> bfsTraversal;
        map<int, bool> visited;
        for (int i = 0; i < n; i++) {
            //if not visited, then only call bfs for that node
            if (!visited[i]) 
                bfsHelper(i, adj, visited, bfsTraversal);
        }
        return bfsTraversal;
    }

    void bfsHelper(int node, vector<vector<int>> &adj, map<int, bool> &visited, vector<int> &bfsTraversal) {
        // create a queue for bfs
        queue<int> q;
        // mark the current node as visited and enqueue it
        visited[node] = true;
        q.push(node);

        while(!q.empty()) {
            int frontNode = q.front();
            q.pop();

            //store the front node in the bfs traversal
            bfsTraversal.push_back(frontNode);

            //traverse all the adjacent nodes of the front node
            for(auto neighbor : adj[frontNode]) {
                if(!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
    }
};