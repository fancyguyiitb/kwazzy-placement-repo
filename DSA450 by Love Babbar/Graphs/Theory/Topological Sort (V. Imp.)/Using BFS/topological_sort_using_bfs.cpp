// topoligical sort is a linear ordering of vertices in a directed graph such that for every directed edge u->v, vertex u comes before vertex v in the ordering. Topological sorting is mainly used to schedule tasks from given dependencies among tasks. It is only valid for directed acyclic graphs (DAGs). If the graph has a cycle, then topological sorting is not possible.

// this implementation uses bfs to perform topological sort which is known as Kahn's algorithm.
class Solution
{
public:
    vector<int> topoSort(int V, vector<vector<int>> &edges)
    {
        // create adjacency list
        vector<vector<int>> adj(V);
        for (auto edge : edges)
        {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }
        vector<int> ans;
        unordered_map<int, int> indegree;
        queue<int> q;

        // find the indegree of all the nodes in the graph
        for (int i = 0; i < V; i++)
        {
            for (auto nbr : adj[i])
                indegree[nbr]++;
        }

        // add all nodes with indegree 0 to the queue
        for (int i = 0; i < V; i++)
        {
            if (indegree[i] == 0)
                q.push(i);
        }

        // perform bfs
        while (!q.empty())
        {
            int node = q.front();
            q.pop();

            // store the node in the answer vector
            ans.push_back(node);

            // decrease the indegree of all the adjacent nodes of the current node
            for (auto nbr : adj[node])
            {
                indegree[nbr]--;
                // if indegree of the adjacent node becomes 0, then add it to the queue
                if (indegree[nbr] == 0)
                    q.push(nbr);
            }
        }

        return ans;
    }
};