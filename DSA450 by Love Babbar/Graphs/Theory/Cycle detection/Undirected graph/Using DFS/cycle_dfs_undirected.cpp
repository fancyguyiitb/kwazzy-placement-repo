#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    bool isCycle(int V, vector<vector<int>>& edges) {
        //create adjacency list
        vector<vector<int>> adj(V);
        for(int i=0;i<edges.size();i++){
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        unordered_map<int,bool> visited;
        unordered_map<int,int> parent;

        //process all components of the graph
        for(int i=0;i<V;i++){
            if(!visited[i]){
                //for the first node, we can mark its parent as -1, because it has no parent
                parent[i] = -1;
                if(dfs(i,adj,visited,parent)){
                    return true;
                }
            }
        }
        return false;
    }

    bool dfs(int node, vector<vector<int>> &adj, unordered_map<int,bool> &visited, unordered_map<int,int> &parent) {
        visited[node] = true;

        //traverse all the adjacent nodes of the node
        for(auto neighbor : adj[node]){
            //if neighbor is already visited and is not the parent of the node, then there is a cycle, because it means we have found a back edge
            if(visited[neighbor] && parent[node] != neighbor){
                return true;
            }
            //if neighbor is not visited, then mark it as visited and recursively call dfs
            else if(!visited[neighbor]){
                parent[neighbor] = node;
                if(dfs(neighbor, adj, visited, parent)){
                    return true;
                }
            }
        }
        return false;
    }
};