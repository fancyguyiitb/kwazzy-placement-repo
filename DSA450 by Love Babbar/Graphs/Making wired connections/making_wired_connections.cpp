#include <bits/stdc++.h>
class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        //count total edges
        int edges = connections.size();
        //if less than n-1 edges then we cannot connect all nodes
        if(edges < n-1) return -1;

        //create adjacency list
        vector<vector<int>> adj(n);
        for(auto it: connections){
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }

        int components = 0;
        vector<int> vis(n, 0);
        for(int i=0; i<n; i++){
            if(!vis[i]){
                components++;
                dfs(i, adj, vis);
            }
        }
        //total components - 1 is the number of edges we need to connect all components
        return components-1;
    }

    void dfs(int node, vector<vector<int>> &adj, vector<int> &vis) {
        //mark current node as visited
        vis[node] = 1;
        for(auto nbr : adj[node]) {
            if(!vis[nbr]) {
                dfs(nbr, adj, vis);
            }
        }
    }

};