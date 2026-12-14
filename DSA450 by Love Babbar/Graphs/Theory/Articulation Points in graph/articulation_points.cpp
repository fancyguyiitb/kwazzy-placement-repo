class Solution {
  public:
    int timer = 0;
    vector<int> articulationPoints(int V, vector<vector<int>>& edges) {

        // Create adjacency list
        vector<vector<int>> adj(V);

        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> vis(V, 0);
        vector<int> tin(V);
        vector<int> low(V);
        vector<int> isAP(V, 0);

        timer = 0;

        // Graph can be disconnected
        for(int i = 0; i < V; i++) {
            if(!vis[i])
                dfs(i, -1, adj, vis, tin, low, isAP);
        }

        vector<int> ans;

        for(int i = 0; i < V; i++) {
            if(isAP[i])
                ans.push_back(i);
        }

        if(ans.empty())
            return {-1};

        return ans;
    }
    
    void dfs(int node, int parent,
             vector<vector<int>>& adj,
             vector<int>& vis,
             vector<int>& tin,
             vector<int>& low,
             vector<int>& isAP) {

        vis[node] = 1;
        tin[node] = low[node] = timer++;

        int children = 0;

        for(int nbr : adj[node]) {

            // Ignore edge to parent
            if(nbr == parent)
                continue;

            if(!vis[nbr]) {

                children++;

                dfs(nbr, node, adj, vis, tin, low, isAP);

                // Update low
                low[node] = min(low[node], low[nbr]);

                // Non-root articulation point
                if(parent != -1 && low[nbr] >= tin[node])
                    isAP[node] = 1;
            }
            else {
                // Back edge
                low[node] = min(low[node], tin[nbr]);
            }
        }

        // Root articulation point
        if(parent == -1 && children > 1) //if the root has more than one child, then it is an articulation point
            isAP[node] = 1; 
    }

};