#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    bool isCycle(int V, vector<vector<int>>& edges) {
        //create adjacency list
        vector<vector<int>> adj(V);
        for(int i=0;i<edges.size();i++){
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        unordered_map<int,bool> visited;
        unordered_map<int,int> parent;

        //process all components of the graph
        for(int i=0;i<V;i++){
            if(!visited[i]){
                if(bfs(i,adj,visited,parent)){
                    return true;
                }
            }
        }
        return false;
    }

    bool bfs(int node, vector<vector<int>> &adj, unordered_map<int,bool> &visited, unordered_map<int,int> &parent) {
        //create a queue for bfs
        queue<int> q;
        q.push(node);
        visited[node] = true;

        //for the first node, we can mark its parent as -1, because it has no parent
        parent[node] = -1;

        while(!q.empty()){
            int frontNode = q.front();
            q.pop();

            //traverse all the adjacent nodes of the frontNode
            for(auto neighbor : adj[frontNode]){
                //if neighbor is already visited and is not the parent of the frontNode, then there is a cycle, because it means we have found a back edge
                if(visited[neighbor] && parent[frontNode] != neighbor){
                    return true;
                }
                //if neighbor is not visited, then mark it as visited and push it into the queue
                else if(!visited[neighbor]){
                    q.push(neighbor);
                    visited[neighbor] = true;
                    parent[neighbor] = frontNode;
                }
            }
        }
        return false;
    }
};