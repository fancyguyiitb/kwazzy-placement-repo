#include <bits/stdc++.h>
class Solution {
  public:
    vector<int> minTime(int V, vector<vector<int>> &edges) {
        //create adj list
        vector<vector<int>> adj(V + 1);
        for(auto edge: edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }

        vector<int> result(V + 1, 0);

        //calculate indegree of all the nodes in the graph
        unordered_map<int, int> indegree;
        for(int i = 1; i <= V; i++) {
            for(auto nbr: adj[i]) {
                indegree[nbr]++;
            }
        }

        //intitliase all nodes having indegree 0 with time 1 and push them into the queue
        for(int i = 1; i <= V; i++) {
            if(indegree[i] == 0) {
                result[i] = 1;
            }
        }

        //create a queue and push all nodes with indegree 0 into it
        queue<int> q;
        for(int i = 1; i <= V; i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        //topological sort using bfs
        while(!q.empty()) {
            int node = q.front();
            q.pop();

            for(auto nbr: adj[node]) {
                indegree[nbr]--;

                //For this prerequisite, nbr can't finish before node + 1; keep the largest such requirement.
                result[nbr] = max(result[nbr], result[node] + 1);

                if(indegree[nbr] == 0) {
                    q.push(nbr);
                }
            }
        }

        //one based indexing, so we will return the result from index 1 to V
        result.erase(result.begin());
        return result;
    }
};