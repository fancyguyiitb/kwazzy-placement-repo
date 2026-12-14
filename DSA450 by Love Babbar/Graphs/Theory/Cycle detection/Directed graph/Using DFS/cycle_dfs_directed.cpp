//we cannot use bfs for cycle detection in directed graph because the edges are directed
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    bool isCyclic(int V, vector<vector<int>> &edges) {
        // create adjacency list
        vector<>vector<int>> adj(V);    
        for (int i = 0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v);
        }

        unordered_map<int, bool> visited;
        unordered_map<int, bool> dfsVisited;
        //call dfs for all components of the graph
        for (int i = 0; i < V; i++) {
            //if the node is not visited, then call dfs for that node
            if (!visited[i]) {
                if (dfs(i, adj, visited, dfsVisited)) {
                    return true;
                }
            }
        }

        return false;
    }

    bool dfs(int node, vector<vector<int>> &adj, unordered_map<int, bool> &visited, unordered_map<int, bool> &dfsVisited) {
        //mark the node as visited and also mark it in the dfsVisited map
        visited[node] = true;
        dfsVisited[node] = true;

        //process all the adjacent nodes of the node
        for(auto nbr : adj[node]) {
            //if this adjacent node is not visited, then call dfs for that node
            if (!visited[nbr]) {
                if (dfs(nbr, adj, visited, dfsVisited)) {
                    return true;
                }
            }
            //else if this node is visited and also present in the dfsVisited map, then we have found a cycle
            else if (visited[nbr] && dfsVisited[nbr]) {
                return true;
            }
        }

        //mark node as not visited in the dfsVisited map, because we are done processing all the adjacent nodes of the node
        dfsVisited[node] = false;
        return false;
    }
};