#include <bits/stdc++.h>

class Solution {
    public:
        void makeSet(vector<int> &parent, vector<int> &rank, int n) {
            for(int i=0; i < n; i++)
                parent[i] = i;
        }

        int findParent(int node, vector<int>& parent) {
            //if we've reached topmost node of the tree, return it
            if(parent[node] == node)
                return node;

            //else we return the parent of parent of that node
            return parent[node] = findParent(parent[node], parent); //we store the top parent as parent of current node so next time we dont have to compute all the way
        }

        //union making function
        void unionSet(int u, int v, vector<int> &parent, vector<int> &rank) {
            u = findParent(u, parent);
            v = findParent(v, parent);

            //higher ranker will become the parent
            if(rank[u] < rank[v]) {
                parent[u] = v
            }
            else if(rank[u] > rank[v]) {
                parent[v] = u
            }

            else {
                parent[v] = u; //either of u/v can be made parent, but make sure to increment the rank
                rank[u]++;
            }
        }

        int minimumSpanningTree(vector<vector<int>> &edges, int n) {
            vector<int> parent(n);
            vector<int> rank(n, 0);
        }
};