#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    bool prerequisiteTasks(int n, vector<vector<int>>& pre) {
        int V = n;
        //create adj list
        vector<vector<int>> adj(V);
        for(auto edge: pre) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }

        //essentially, it has to be a directed acyclic graph (DAG) for the tasks to be completed
        unordered_map<int, bool> visited;
        unordered_map<int, bool> dfsVisited;

        for(int i=0; i < V; i++) {
            if(!visited[i]) {
                if(dfs(i, adj, visited, dfsVisited)) {
                    return true;
                }
            }
        }
        return false;
    }

    bool dfs(int node, vector<vector<int>> &adj, unordered_map<int, bool> &visited, unordered_map<int, bool> &dfsVisited) {
        visited[node] = true;
        dfsVisited[node] = true;
        for(auto neighbor: adj[node]) {
            if(!visited[neighbor]) { //if the neighbor is not visited, then call dfs for that neighbor
                if(dfs(neighbor, adj, visited, dfsVisited)) {
                    return true;
                }
            }

            //if the neighbor is visited and also present in the dfsVisited map, then we have found a cycle
            else if(visited[neighbor] && dfsVisited[neighbor])
            {
                return true;
            }
        }
        dfsVisited[node] = false;
        return false; //no cycle found
    }
};