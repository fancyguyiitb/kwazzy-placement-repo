#include <bits/stdc++.h>

class Solution {
  public:
    static bool Compare(vector<int> &a, vector<int> &b) {
      return a[2] < b[2];
    }

    int kruskalsMST(int V, vector<vector<int>> &edges) {
      vector<int> parent(V);
      vector<int> rank(V, 0);
      makeSet(parent, rank, V);

      //sort all edges based on their weights
      sort(edges.begin(), edges.end(), Compare);

      int minWeight = 0;

      for(int i=0; i < edges.size(); i++) {
        int u = findParent(edges[i][0], parent);
        int v = findParent(edges[i][1], parent);
        int wt = edges[i][2];

        //parents unequal, merge them
        if(u != v) {
          minWeight += wt;
          unionSet(u, v, parent, rank);
        }
      }

      return minWeight;
    }

    void makeSet(vector<int> &parent, vector<int> &rank, int n) {
        for(int i=0; i < n; i++)
            parent[i] = i;
    }

    int findParent(int node, vector<int>& parent) {
        //if we've reached topmost node of the tree, return it
        if(parent[node] == node)
            return node;

        //else we return the parent of parent of that node
        return parent[node] = findParent(parent[node], parent); //we store the top parent as parent of current node so next time we dont have to compute all the way
    }

    //union making function
    void unionSet(int u, int v, vector<int> &parent, vector<int> &rank) {
        u = findParent(u, parent);
        v = findParent(v, parent);

        //higher ranker will become the parent
        if(rank[u] < rank[v]) {
            parent[u] = v;
        }
        else if(rank[u] > rank[v]) {
            parent[v] = u;
        }

        else {
            parent[v] = u; //either of u/v can be made parent, but make sure to increment the rank
            rank[u]++;
        }
    }
};