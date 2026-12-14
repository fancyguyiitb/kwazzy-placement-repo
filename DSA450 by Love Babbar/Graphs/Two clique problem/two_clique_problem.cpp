#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    bool canBeDivided(int V, vector<vector<int>> &edges) {
        //A Clique is a subgraph of graph such that all vertices in subgraph are completely connected with each other. A graph can be divided in two cliques if its complement graph is Bipartitite

        // create the complement graph as a list of EDGE PAIRS (not an adjacency list), since that's
        // what isBipartite expects (it does edge[0]/edge[1] on each entry). Only scanning j > i (not
        // every ordered pair) avoids discovering — and pushing — the same complement edge twice.
        vector<vector<int>> complementEdges;
        for(int i = 0; i < V; i++) {
            for(int j = i + 1; j < V; j++) {
                if(find(edges.begin(), edges.end(), vector<int>{i, j}) == edges.end() && find(edges.begin(), edges.end(), vector<int>{j, i}) == edges.end()) {
                    complementEdges.push_back({i, j});
                }
            }
        }

        return isBipartite(V, complementEdges);
    }

    // A graph is bipartite iff it's 2-colorable (no edge connects two same-colored vertices), so
    // this reuses the exact same backtracking as the M Coloring Problem with m fixed to 2.
    bool isBipartite(int V, vector<vector<int>> &edges) {
        // create adj list
        vector<vector<int>> adj(V);
        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> color(V, 0);
        return solveRec(0, adj, V, 2, color);
    }

    bool solveRec(int node, vector<vector<int>> &adj, int V, int m, vector<int> &color) {
        if(node == V) {
            return true;
        }

        for(int col = 1; col <= m; col++) {
            if(isSafe(node, adj, color, col)) {
                // color the node
                color[node] = col;

                // recursive call
                if(solveRec(node + 1, adj, V, m, color))
                    return true;

                // backtrack
                color[node] = 0;
            }
        }

        return false;
    }


    bool isSafe(int node, vector<vector<int>> &adj, vector<int> &color, int col) {
        for(auto nbr : adj[node]) {
            if(color[nbr] == col) {
                return false;
            }
        }
        return true;
    }
};