#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // "Horizontal distance" (HD) assigns each node a column: root=0, left child=parent-1,
    // right child=parent+1. The top view is the FIRST node encountered at each HD. Since this is
    // a level-order BFS, the first node reached at a given HD is always the shallowest (topmost)
    // one — any later node at that same HD, found deeper in the tree, is correctly ignored.
    vector<int> topView(Node *root) {
        queue<pair<Node*, int>> q; // pair of node and its horizontal distance
        map<int, int> m; // map (sorted by HD) to store the first node at each horizontal distance
        vector<int> ans;

        if(!root)
            return ans;

        q.push({root, 0}); // root has horizontal distance 0

        while(!q.empty()) {
            auto front = q.front();
            q.pop();


            int hd = front.second; // horizontal distance
            Node* frontNode = front.first;

            if(m.find(hd) == m.end()) { // if this horizontal distance hasn't been encountered before
                m[hd] = frontNode->data; // store the node's data for this horizontal distance
            }

            if(frontNode->left)
                q.push({frontNode->left, hd - 1}); // left child has horizontal distance -1
            if(frontNode->right)
                q.push({frontNode->right, hd + 1}); // right child has horizontal distance +1
        }

        // map is sorted by HD ascending, so iterating it directly gives left-to-right view order
        for(auto it : m) {
            ans.push_back(it.second);
        }
        return ans; // return the top view nodes in order of their horizontal distances
    }
};