#include <bits/stdc++.h>
class Solution {
  public:
    vector<int> bellmanFord(int V, vector<vector<int>>& edges, int src) { //works for negative weights as well, provided there is NO negative weight cycle: can also use it to find negative cycle in a graph

        //can also apply to undirecte graph after converting to directed graph
        int n = V;
        vector<int> dist(n, 1e8);
        //mark src distance as 0
        dist[src] = 0;

        //apply formaula n-1 times on all edges
        for(int i=1; i<=n; i++) {
            for(auto edge : edges) {
                int u = edge[0];
                int v = edge[1];
                int wt = edge[2];

                if(dist[u] != 1e8 && dist[u] + wt < dist[v])
                    dist[v] = dist[u] + wt;
            }
        }

        //apply formula one more time, if any distance gets updated, we can say negative cycle exists
        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int wt = edge[2];

            if(dist[u] != 1e8 && dist[u] + wt < dist[v])
                return {-1};
        }

        return dist;

    }
};
