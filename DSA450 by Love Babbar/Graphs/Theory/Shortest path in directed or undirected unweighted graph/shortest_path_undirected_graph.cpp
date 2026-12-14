#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<int> shortestPath(int V, vector<vector<int>> &edges, int src, int dest) {
        // create adjacency list
        vector<vector<int>> adj(V);
        for(int i=0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> ans;
        unordered_map<int, bool> visited;
        unordered_map<int, int> parent;

        //build parent array using bfs, as in bfs we always travel all noes in the shortest way possible
        for(int i=0; i < V; i++) {
            if(!visited[i])
                bfs(i, adj, visited, parent);
        }

        int currenNode = dest;
        ans.push_back(currNode);

        while(currNode != src) {
            currNode = parent[currNode];
            ans.push_back(currNode);
        }
        
        //answer is in reverse order, so reverse it
        reverse(ans.begin(), ans.end());
        
        return ans;
    }

    void bfs(int node, vector<vector<int>> &adj, unordered_map<int, bool> &visited, unordered_map<int, int> &parent) {
        //mark src node parent as -1
        parent[node] = -1;
        q.push(node);

        while(!q.empty()) {
            int front = q.front();
            q.pop();

            for(auto nbr : adj[front]) {
                if(!visited[nbr]) {
                    visited[nbr] = true;
                    parent[nbr] = front;
                    q.push(nbr);
                }
            }
        }
    }
};