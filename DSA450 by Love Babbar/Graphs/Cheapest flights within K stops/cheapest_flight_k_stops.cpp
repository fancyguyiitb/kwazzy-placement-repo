#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // unordered_map<int, list<pair<int, int>>> adj;
        // for(int i=0; i < flights.size(); i++) {
        //     int u = flights[i][0];
        //     int v = flights[i][1];
        //     int wt = flights[i][2];

        //     adj[u].push_back({v, wt});
        // }
        // //<src, k>
        // vector<vector<int>> dp(n, vector<int>(k + 1, -1));

        int ans = solveTab(n, flights, src, dst, k);

        return ans == INT_MAX ? -1 : ans;
    }

    int solveTab(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        unordered_map<int, list<pair<int, int>>> adj;
        for(int i=0; i < flights.size(); i++) {
            int u = flights[i][0];
            int v = flights[i][1];
            int wt = flights[i][2];

            adj[u].push_back({v, wt});
        }

        // dp[node][s+1] mirrors solveMem(node, dst, s, ...): min cost from node to dst using at most
        // s more stops. s ranges from -1 (no edges left to take) to k, so we shift every index by +1
        // to store the s = -1 base row (index 0) without needing negative array indices.
        vector<vector<int>> dp(n, vector<int>(k + 2, INT_MAX));

        // Build up from s = -1 (fewest stops allowed) to s = k (most stops allowed), same order the
        // recursive version needs its subproblems solved in: dp[.][s] depends only on dp[.][s-1].
        for(int s = -1; s <= k; s++) {
            for(int node = 0; node < n; node++) {
                //if we arrived at destination, cost is 0 regardless of stops remaining
                if(node == dst) {
                    dp[node][s + 1] = 0;
                    continue;
                }
                //base case: no stops left and we're not already at dst -> unreachable from here
                if(s < 0) {
                    dp[node][s + 1] = INT_MAX;
                    continue;
                }
                //otherwise, we need to consider all outgoing flights
                int best = INT_MAX;
                for(auto nbr : adj[node]) {
                    int nextNode = nbr.first;
                    int nextNodeCost = nbr.second;

                    // dp[nextNode][s] holds the already-computed answer for "s - 1 stops remaining"
                    // (shifted by the +1 offset), i.e. the previous outer-loop iteration's row
                    int remaining = dp[nextNode][s];

                    if(remaining != INT_MAX)
                        best = min(best, nextNodeCost + remaining);
                }
                dp[node][s + 1] = best;
            }
        }

        return dp[src][k + 1];
    }

    int solveMem(int n, unordered_map<int, list<pair<int, int>>> &adj, int src, int dest, int k, vector<vector<int>> &dp) {
        //base case
        if(src == dest)
            return 0;

        if(k < 0)
            return INT_MAX;

        if(dp[src][k] != -1)
            return dp[src][k];

        int ans = INT_MAX;

        //try every flight starting from src
        for(auto nbr : adj[src]) {
            int nextNode = nbr.first;
            int nextNodeCost = nbr.second;

            int remaining = solveMem(n, adj, nextNode, dest, k-1, dp);

            if(remaining != INT_MAX)
                ans = min(ans, nextNodeCost + remaining);
        }

        return dp[src][k] = ans;
    }

    int solveRec(int n, unordered_map<int, list<pair<int, int>>> &adj, int src, int dest, int k) {
        //base case
        if(src == dest)
            return 0;

        if(k < 0)
            return INT_MAX;

        int ans = INT_MAX;

        //try every flight starting from src
        for(auto nbr : adj[src]) {
            int nextNode = nbr.first;
            int nextNodeCost = nbr.second;

            int remaining = solveRec(n, adj, nextNode, dest, k-1);

            if(remaining != INT_MAX)
                ans = min(ans, nextNodeCost + remaining);
        }

        return ans;
    }
};