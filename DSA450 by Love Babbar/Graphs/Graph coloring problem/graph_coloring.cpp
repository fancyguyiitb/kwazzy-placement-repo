class Solution {
public:
    //we can use the m coloring problem to find the minimum number of colors required to color a graph such that no two adjacent vertices have the same color. The function graphColoring takes the number of vertices V and a list of edges as input and returns the minimum number of colors needed.
    int graphColoring(int V, vector<vector<int>>& edges) {

        vector<vector<int>> adj(V);

        for (auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> color(V, 0);

        for (int m = 1; m <= V; m++) { //max possible colors can be equal to number of vertices in the graph

            if (solveRec(0, adj, color, V, m))
                return m;
        }

        return V;
    }

    bool solveRec(int node,
                  vector<vector<int>>& adj,
                  vector<int>& color,
                  int V,
                  int m) {

        if (node == V)
            return true;

        for (int col = 1; col <= m; col++) {

            if (isSafe(node, adj, color, col)) {

                color[node] = col;

                if (solveRec(node + 1, adj, color, V, m))
                    return true;

                color[node] = 0; // backtrack
            }
        }

        return false;
    }

    bool isSafe(int currNode,
                vector<vector<int>>& adj,
                vector<int>& color,
                int col) {

        for (int neighbor : adj[currNode]) {

            if (color[neighbor] == col)
                return false;
        }

        return true;
    }
};