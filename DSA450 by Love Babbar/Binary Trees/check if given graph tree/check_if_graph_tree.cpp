#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // A graph with n nodes is a (connected, acyclic) tree iff it has exactly n-1 edges AND
    // contains no cycle. Edge count alone isn't sufficient (e.g. two separate components, one with
    // a cycle and one isolated node, can also sum to n-1 edges) — so union-find is used below to
    // explicitly detect any cycle while processing the edges; n-1 edges + 0 cycles together also
    // guarantee full connectivity (a forest with n-1 edges across k components would need n-k
    // edges to be acyclic, so n-1 edges acyclic forces k=1).
    bool isTree(int n, int m, vector<vector<int>> &edges) {
        //a tree with n nodes has n-1 edges
        if (m != n - 1)
            return false;

        //initially every node is in its own set
        vector<int> parent(n);
        vector<int> rank(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        //process every edge of the graph
        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            //if both u and v belong to the same set, then there is a cycle in the graph
            if(!unionSet(u, v, parent, rank))
                return false;
        }

        return true; //n-1 edges and no cycle, so the graph is a tree
    }

    // Unions the sets containing u and v; returns false if they were ALREADY in the same set
    // (i.e. this edge would connect two already-connected nodes, forming a cycle).
    bool unionSet(int u, int v, vector<int> &parent, vector<int> &rank) {
        int pu = findParent(u, parent);
        int pv = findParent(v, parent);

        if(pu == pv) //both u and v belong to the same set
            return false;

        //union by rank: attach the shorter tree under the taller one to keep find() near O(1)
        if(rank[pu] < rank[pv])
            parent[pu] = pv;
        else if(rank[pu] > rank[pv])
            parent[pv] = pu;
        else {
            parent[pv] = pu;
            rank[pu]++;
        }

        return true;
    }

    // Finds the representative of u's set, with path compression (every visited node gets
    // re-pointed directly at the root) so future lookups along this path are near O(1).
    int findParent(int u, vector<int> &parent) {
        if(parent[u] == u)
            return u;
        return parent[u] = findParent(parent[u], parent);
    }
};