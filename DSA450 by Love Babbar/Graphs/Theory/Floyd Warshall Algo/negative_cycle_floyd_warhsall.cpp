#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        bool detectNegCycle(int V, vector<vector<int>> &edges) {
            // Use a bounded sentinel (not INT_MAX) for "infinity": INT_MAX + INT_MAX in the relaxation step
            // below would be signed integer overflow (undefined behavior), whereas 1e8 + 1e8 safely fits
            // in an int. This mirrors the sentinel used in floyd_wasrhall_algo.cpp.
            const int INF = 1e8;

            //create a distance array and initialize it with infinity
            vector<vector<int>> dist(V, vector<int>(V, INF));

           //create adj list (edges are directed: u -> v with weight wt)
           vector<vector<pair<int, int>>> adj(V);
           for(auto it: edges) {
               int u = it[0];
               int v = it[1];
               int wt = it[2];

               adj[u].push_back({v, wt});
           }

           //convert adj list to distance matrix
           for(int i = 0; i < V; i++) {
               dist[i][i] = 0;
               for(auto it: adj[i]) {
                   int v = it.first;
                   int wt = it.second;

                   // Take the min, not a plain overwrite: if the input has parallel edges between the same
                   // pair of vertices, only the cheapest one should seed the distance matrix, otherwise a
                   // later (more expensive) duplicate edge would incorrectly clobber a cheaper one.
                   dist[i][v] = min(dist[i][v], wt);
               }
           }

            //floyd warshall algo
            for(int via = 0; via < V; via++) {
                for(int i = 0; i < V; i++) {
                    for(int j = 0; j < V; j++) {
                        // only relax through `via` if both legs are already reachable, otherwise we'd be
                        // adding two "infinity" sentinels together
                        if(dist[i][via] != INF && dist[via][j] != INF) {
                            dist[i][j] = min(dist[i][j], dist[i][via] + dist[via][j]);
                        }
                    }
                }
            }

            //check for negative cycle: after running Floyd-Warshall, a vertex can only have dist[i][i] < 0
            //if some path leaves i and comes back to i with a net negative weight, i.e. a negative cycle
            //through i
            for(int i = 0; i < V; i++) {
                if(dist[i][i] < 0) {
                    return true;
                }
            }
            return false;
        }
};