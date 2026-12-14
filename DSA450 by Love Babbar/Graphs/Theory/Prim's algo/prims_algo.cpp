#include <bits/stdc++.h>
class Solution {
  public:
    int spanningTree(int V, vector<vector<int>>& edges) {
      //parent array to track parent
      vector<int> parent(V, -1);
      //mst array to track which element is already in mst
      vector<bool> mst(V, false);
      //key array to store weights to reach that particular node
      vector<int> key(V, INT_MAX);

      //create adj list
      vector<vector<pair<int, int>>> adj(V);
      for(auto edge : edges) {
        int u = edge[0], v = edge[1], wt = edge[2];

        adj[u].push_back({wt, v});
        adj[v].push_back({wt, u});
      }
      
      //mark src node key as 0
      key[0] = 0;
      parent[0] = -1;

      //process each node
      for(int i=0; i < V; i++) {
        //find minimum from key array, which is not in mst
        int mini = INT_MAX;
        int u = -1;
        for(int v = 0; v < V; v++) {
          if(mst[v] == false && key[v] < mini) {
            u = v;
            mini = key[v];
          }
        }

        //mark this minimum node as true
        mst[u] = true;

        //process the adjacent nodes
        for(auto it : adj[u]) {
          int nbr = it.second;
          int wt = it.first;

          if(mst[nbr] == false && wt < key[nbr]) {
            parent[nbr] = u;
            key[nbr] = wt;
          }
        }
      }
      
      //store the spanning tree; we will have V - 1 entries
      vector<vector<int>> spanTree;
      for(int i=1; i < V; i++) 
        spanTree.push_back({parent[i], i, key[i]});
  
      int sum = 0;
      for(auto it : spanTree) 
        sum += it[2];
  
      return sum;
    }
};