#include <bits/stdc++.h>
class Solution {
  public:
    int timer = 0;

    bool isBridge(int V, vector<vector<int>> &edges, int c, int d) {
        // create adj list
        vector<vector<int>> adj(V);
        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        //initialise visited array, tin, and low
        vector<int> vis(V, 0);
        vector<int> t_in(V);
        vector<int> low(V);

        vector<vector<int>> bridges;

        //reset timer, in case isBridge is called more than once
        timer = 0;

        //call dfs to populate bridges array, covering disconnected components too
        for(int i = 0; i < V; i++) {
            if(!vis[i])
                dfs(i, -1, vis, adj, t_in, low, bridges);
        }

        //now check in the bridges array if there is a bridge between c and d
        for(auto &bridge : bridges) {
            int u = bridge[0];
            int v = bridge[1];
            if((u == c && v == d) || (u == d && v == c))
                return true;
        }

        return false;
    }

    void dfs(int node, int parent, vector<int> &vis, vector<vector<int>> &adj, vector<int> &t_in, vector<int> &low, vector<vector<int>> &bridges) {
        //mark curr node as visited
        vis[node] = 1;
        t_in[node] = low[node] = timer++;

        //process the adjacent nodes
        for(auto it : adj[node]) {
            if(it == parent)
                continue;

            if(vis[it] == false) {
                dfs(it, node, vis, adj, t_in, low, bridges);
                //update low
                low[node] = min(low[node], low[it]);

                //check if this edge can be a bridge
                if(low[it] > t_in[node]) {
                    bridges.push_back({it, node});
                }
            }

            //back edge: use t_in[it], not low[it] -- low[it] isn't finalized yet
            //since 'it' is still an active ancestor on the recursion stack
            else {
                low[node] = min(low[node], t_in[it]);
            }
        }
    }
};