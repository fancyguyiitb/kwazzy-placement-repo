#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    vector<int> dijkstra(int V, vector<vector<int>> &edges, int src) {
        // Create adjacency list
        vector<vector<pair<int,int>>> adj(V);

        for(int i = 0; i < edges.size(); i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            int w = edges[i][2];

            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        // Choose either implementation
        return dijkstraUsingSet(V, adj, src);
        // return dijkstraUsingHeap(V, adj, src);
    }


    // --------------------------------------------------
    // Dijkstra using SET
    // --------------------------------------------------

    vector<int> dijkstraUsingSet(
        int V,
        vector<vector<pair<int,int>>> &adj,
        int src
    ) {

        // {distance, node}
        set<pair<int,int>> st;

        vector<int> dist(V, INT_MAX);
        //mark distance to src as 0
        dist[src] = 0;
        st.insert({0, src});

        while(!st.empty()) {

            auto top = *(st.begin());

            int currNodeDist = top.first;
            int currNode = top.second;

            // Remove current minimum: important!
            st.erase(st.begin());

            for(auto nbr : adj[currNode]) {

                int adjNode = nbr.first;
                int edgeWt = nbr.second;

                if(currNodeDist + edgeWt < dist[adjNode]) {

                    // Remove old entry if it exists
                    if(dist[adjNode] != INT_MAX)
                        st.erase({dist[adjNode], adjNode})

                    // Update distance
                    dist[adjNode] = currNodeDist + edgeWt;

                    // Insert new distance
                    st.insert({dist[adjNode], adjNode});
                }
            }
        }

        return dist;
    }


    // --------------------------------------------------
    // Dijkstra using MIN HEAP
    // --------------------------------------------------

    vector<int> dijkstraUsingHeap(
        int V,
        vector<vector<pair<int,int>>> &adj,
        int src
    ) {

        // {distance, node}
        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        vector<int> dist(V, INT_MAX);

        dist[src] = 0;
        //distance to node, then node value, to maintain lowest distance at top of min heap
        pq.push({0, src});

        while(!pq.empty()) {

            auto top = pq.top();
            pq.pop();

            int currNodeDist = top.first;
            int currNode = top.second;

            // Ignore stale entry
            if(currNodeDist > dist[currNode])
                continue;

            for(auto nbr : adj[currNode]) {

                int adjNode = nbr.first;
                int edgeWt = nbr.second;

                if(currNodeDist + edgeWt < dist[adjNode]) {

                    dist[adjNode] = currNodeDist + edgeWt;

                    pq.push({dist[adjNode], adjNode});
                }
            }
        }

        return dist;
    }
};