//cycle detection in directed graph using bfs requires the use of topological sort, as it is only valid when we have a directed acyclic graph (DAG). If we can perform a topological sort on the graph, then it is acyclic. If we cannot perform a topological sort, then the graph contains a cycle.

//we cannot use bfs for cycle detection in directed graph because the edges are directed
class Solution {
  public:
    bool isCyclic(int V, vector<vector<int>> &edges) {
        // create adjacency list
        vector<vector<int>> adj(V);
        for (int i = 0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v);
        }

        //call bfs function to perform topological sort and check if the graph is acyclic or not
        vector<int> topoSort = bfs(V, adj);

        //if this is a valid topological sort, then the graph is acyclic and does not contain a cycle.
        if (topoSort.size() == V) {
            return false;
        }
        //else if the topological sort is not valid (size of topological sort is less than V), then the graph contains a cycle.
        return true;
    }

    vector<int> bfs(int V, vector<vector<int>> &adj) {
        vector<int> ans;
        unordered_map<int, int> indegree;
        queue<int> q;

        //calculate indegree of all nodes in graph
        for(int i=0; i < V; i++) {
            for(auto nbr : adj[i])
                indegree[nbr]++;
        }

        //push all nodes with indegree 0 to the queue
        for(int i=0; i < V; i++) {
            if(indegree[i] == 0)
                q.push(i);
        }

        //perform bfs
        while(!q.empty()) {
            int node = q.front();
            q.pop();

            //add node to the answer vector
            ans.push_back(node);

            //process all the adjacent nodes of the current node
            for(auto nbr : adj[node]) {
                indegree[nbr]--;
                //if the indegree of the adjacent node becomes 0, then push it to the queue
                if(indegree[nbr] == 0)
                    q.push(nbr);
            }
        }

        return ans;
    } 
};