#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    //even if we apply dijkstra's algorithm on all vertices, it will not work for negative weights, so we use floyd warshall algo
    //but if the graph has no negative weights, we can use dijkstra's algorithm on all vertices to find all pair shortest path, and time complexity will be O(V*(V+E)logV) which is better than O(V^3) of floyd warshall algo
    void floydWarshall(vector<vector<int>> &dist) {
        //different from dijkstra and bellman-ford, as this is not a single source shortest path algorithm, but an all pair shortest path algorithm
        //it is a multi source shortest path algo, also helps find negative weight cycles in the graph

        // dist is assumed to already be the adjacency matrix: dist[i][j] = edge weight (or 1e8 as "infinity"
        // sentinel if no direct edge), and dist[i][i] = 0 for every vertex. This function updates it in place
        // to become the all-pairs shortest distance matrix.

        //try going through all the vertices and check if the distance from i to j can be minimized by going through k
        int V = dist.size();

        // via must be the OUTERMOST loop: dist[i][via] and dist[via][j] used inside iteration `via` must
        // already reflect the best paths using only vertices {0..via-1} as intermediates, which only holds
        // if we finish relaxing through each `via` completely before moving to the next one.
        for(int via = 0; via < V; via++) {

            for(int i = 0; i < V; i++) {

                for(int j = 0; j < V; j++) {

                    // 1e8 is the "unreachable" sentinel; only relax i->j through `via` if both the i->via
                    // and via->j legs are already reachable, otherwise the sum would be a meaningless
                    // (and potentially overflowing) "infinity + infinity" value.
                    if(dist[i][via] != 1e8 && dist[via][j] != 1e8) {
                        dist[i][j] = min(dist[i][j], dist[i][via] + dist[via][j]);
                    }

                }

            }

        }

        // After all V iterations, dist[i][j] holds the shortest distance from i to j using any vertices as
        // intermediates. If the graph has a negative weight cycle, dist[i][i] will end up negative for some
        // vertex i on that cycle (see negative_cycle_floyd_warhsall.cpp for that check).
    }
};