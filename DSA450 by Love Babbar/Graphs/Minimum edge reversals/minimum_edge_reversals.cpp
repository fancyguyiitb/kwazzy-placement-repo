#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int minimumEdgeReversal(vector<vector<int>> &edges, int n, int src, int dst) {
        // build a weighted graph out of the DIRECTED input edges: travelling an edge in its
        // original direction is free (weight 0), travelling it backwards means it has to be
        // reversed first, costing 1. This turns "fewest reversals" into a shortest-path problem.
        unordered_map<int, vector<pair<int, int>>> adj;
        for (auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            //add the edge with weight 0 for the original direction
            adj[u].push_back({v, 0});
            //add the edge with weight 1 for the reversed direction
            adj[v].push_back({u, 1});
        }

        //since edge weights are either 0 or 1, we can use 0-1 BFS to find the minimum edge reversals
        // (a deque-based Dijkstra variant: 0-weight relaxations go to the front so they're processed
        // before any 1-weight edge already queued, keeping the deque roughly sorted by distance)
        vector<int> dist(n + 1, INT_MAX);
        deque<int> q;
        dist[src] = 0;
        q.push_back(src);

        while (!q.empty()) {
            int node = q.front();
            q.pop_front();

            // dist[node] is always read fresh here, so even if `node` was pushed multiple times
            // (once per relaxation that improved it), every pop uses its current best distance —
            // stale queue entries just do redundant (but harmless) work instead of corrupting dist[]
            for (auto nbr : adj[node]) {
                int nextNode = nbr.first;
                int edgeWeight = nbr.second;

                if (dist[node] + edgeWeight < dist[nextNode]) {
                    dist[nextNode] = dist[node] + edgeWeight;

                    // free (0-cost) moves should be explored before any pending 1-cost move,
                    // so they jump to the front instead of waiting at the back of the deque
                    if(edgeWeight == 0)
                        q.push_front(nextNode);
                    else
                        q.push_back(nextNode);
                }
            }
        }
        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};