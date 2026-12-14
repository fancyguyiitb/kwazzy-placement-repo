// topoligical sort is a linear ordering of vertices in a directed graph such that for every directed edge u->v, vertex u comes before vertex v in the ordering. Topological sorting is mainly used to schedule tasks from given dependencies among tasks. It is only valid for directed acyclic graphs (DAGs). If the graph has a cycle, then topological sorting is not possible.

// this implementation uses dfs to perform topological sort. We can also use bfs to perform topological sort, which is known as Kahn's algorithm.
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
    unordered_map<int, bool> visited;
    stack<int> st;

    // call dfs for all components of the graph
    for (int i = 0; i < V; i++)
    {
      // if current node is not visited, then call dfs for that node
      if (!visited[i])
      {
        dfs(i, adj, visited, st);
      }
    }

    // stack will contain the topological sort in reverse order, so we need to pop elements from the stack and add them to the answer vector
    while (!st.empty())
    {
      ans.push_back(st.top());
      st.pop();
    }

    return ans;
  }

  void dfs(int node, vector<vector<int>> &adj, unordered_map<int, bool> &visited, stack<int> &st)
  {
    // mark current node as visited
    visited[node] = true;

    // process all the adjacent nodes of the current node
    for (auto nbr : adj[node])
    {
      if(!visited[nbr])
      {
        dfs(nbr, adj, visited, st);
      }
    }
    // push the current node to the stack while returning from the recursion, so that it is added to the topological sort after all its adjacent nodes have been processed
    st.push(node);
  }
};