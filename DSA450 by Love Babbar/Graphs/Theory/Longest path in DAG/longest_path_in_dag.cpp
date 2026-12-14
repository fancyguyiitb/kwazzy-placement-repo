#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<int> maxDistance(int V, int src, vector<vector<int>> &edges) {
        //create adj list
        vector<vector<pair<int, int>>> adj(V);
        for(auto edge: edges) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];
            adj[u].push_back({v, w});
        }

        //find topological sort, it will help us to find the longest path from src to dest
        stack<int> topo;
        vector<int> visited(V, 0);
        for(int i=0; i < V; i++) {
            if(!visited[i]) {
                dfs(i, visited, adj, topo);
            }
        }

        //create a distance array and initialize it with a minimum value
        vector<int> dist(V, INT_MIN);
        //mark src distance as 0
        dist[src] = 0;

        while(!topo.empty()) {
            int node = topo.top();
            topo.pop();

            if(dist[node] == INT_MIN) {
                continue;
            }
            else {
                for(auto nbr : adj[node]) {
                    int nbrNode = nbr.first;
                    int weight = nbr.second;
                    if(dist[node] + weight > dist[nbrNode]) {
                        dist[nbrNode] = dist[node] + weight;
                    }
                }
            }
        }
        return dist;
    }

    void dfs(int node, vector<int>& visited,
             vector<vector<pair<int, int>>>& adj, stack<int>& topo) {
        visited[node] = 1;
        for(auto nbr : adj[node]) {
            int nbrNode = nbr.first;
            if(!visited[nbrNode])
                dfs(nbrNode, visited, adj, topo);
        }
        topo.push(node);
    }
};