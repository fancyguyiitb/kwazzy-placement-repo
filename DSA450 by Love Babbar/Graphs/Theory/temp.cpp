#include <bits/stdc++.h>;

class Solution {
public:
    long long minimumFuelCost(vector<vector<int>>& roads, int seats) {
        int n = roads.size() + 1; //because tree
        vector<vector<int>> adj(n);
        for(auto edge : roads) {
            int u = edge[0], v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> vis(n, false);
    }

    long long dfs(int node, int parent, vector<vector<int>> &adj, int seats, int &ans) {
        long long people = 1;

        for(auto nbr : adj[node]) {
            if(nbr == parent)
                continue;

            long long subtreePeople = dfs(nbr, node, adj, seats, ans);

            ans += (subtreePeople + seats - 1) / seats;

            people += subtreePeople;
        }

        return people;
    }
};