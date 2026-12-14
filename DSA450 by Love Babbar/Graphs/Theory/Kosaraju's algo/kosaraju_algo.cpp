#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void topo(int node,
              unordered_map<int, bool> &vis,
              unordered_map<int, list<int>> &adj,
              stack<int> &st) {

        vis[node] = true;

        for(auto nbr : adj[node]) {
            if(!vis[nbr])
                topo(nbr, vis, adj, st);
        }

        st.push(node);
    }

    int countSCC(int V, vector<vector<int>> &edges) {

        // 1. Create adjacency list
        unordered_map<int, list<int>> adj;

        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }

        // 2. Topological ordering using DFS
        stack<int> st;
        unordered_map<int, bool> vis;

        for(int i = 0; i < V; i++) {
            if(!vis[i])
                topo(i, vis, adj, st);
        }

        // 3. Transpose the graph
        unordered_map<int, list<int>> transpose;

        for(int i = 0; i < V; i++) {
            for(auto nbr : adj[i]) {
                transpose[nbr].push_back(i);
            }
        }

        // 4. RESET visited array
        vis.clear();

        // 5. DFS on transpose in decreasing finishing-time order
        int count = 0;

        while(!st.empty()) {
            int node = st.top();
            st.pop();

            if(!vis[node]) {
                count++;

                stack<int> temp;
                topo(node, vis, transpose, temp);
            }
        }

        return count;
    }
};