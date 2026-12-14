#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> findEulerPath(int V, vector<vector<int>>& edges) {
        int E = edges.size();

        // Adjacency list: {neighbor, edge ID}
        vector<vector<pair<int, int>>> adj(V);
        vector<int> degree(V, 0);

        for (int id = 0; id < E; id++) {
            int u = edges[id][0];
            int v = edges[id][1];

            adj[u].push_back({v, id});
            adj[v].push_back({u, id});

            degree[u]++;
            degree[v]++;
        }

        // Count odd-degree vertices
        int oddCount = 0;

        for (int i = 0; i < V; i++) {
            if (degree[i] % 2 != 0)
                oddCount++;
        }

        // Euler path/circuit exists only with 0 or 2 odd vertices
        if (oddCount != 0 && oddCount != 2)
            return {};

        // Choose starting vertex
        int start = -1;

        if (oddCount == 2) {
            // Euler path: start at an odd-degree vertex
            for (int i = 0; i < V; i++) {
                if (degree[i] % 2 != 0) {
                    start = i;
                    break;
                }
            }
        } else {
            // Euler circuit: start at any non-isolated vertex
            for (int i = 0; i < V; i++) {
                if (degree[i] > 0) {
                    start = i;
                    break;
                }
            }
        }

        // Graph with no edges
        if (start == -1)
            return {0};

        vector<bool> used(E, false);
        stack<int> st;
        vector<int> path;

        st.push(start);

        while (!st.empty()) {
            int node = st.top();

            // Remove edges that have already been used
            while (!adj[node].empty() &&
                   used[adj[node].back().second]) {
                adj[node].pop_back();
            }

            if (adj[node].empty()) {
                // No unused edges left from this node
                path.push_back(node);
                st.pop();
            } else {
                auto [neighbor, edgeId] = adj[node].back();
                adj[node].pop_back();

                if (used[edgeId])
                    continue;

                used[edgeId] = true;
                st.push(neighbor);
            }
        }

        reverse(path.begin(), path.end());

        // Must contain exactly E edges => E + 1 vertices
        if (path.size() != E + 1)
            return {};

        return path;
    }
};