#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Mirror of "top view": same horizontal-distance BFS, but the map entry for each HD is
    // ALWAYS overwritten (not just set once) — so by the time BFS finishes, each HD holds
    // whichever node was visited LAST at that column, which is always the deepest (bottommost)
    // one, since BFS processes shallower levels strictly before deeper ones.
    vector<int> bottomView(Node *root) {
        queue<pair<Node*, int>> q; // pair of node and its horizontal distance
        map<int, int> m; // map (sorted by HD) to store the LAST (deepest) node seen at each HD
        vector<int> ans;

        if(!root)
            return ans;

        q.push({root, 0}); // root has horizontal distance 0

        while(!q.empty()) {
            auto front = q.front();
            q.pop();


            int hd = front.second; // horizontal distance
            Node* frontNode = front.first;

            m[hd] = frontNode->data; // store the node's data for this horizontal distance (overwrites previous if exists)

            if(frontNode->left)
                q.push({frontNode->left, hd - 1}); // left child has horizontal distance -1
            if(frontNode->right)
                q.push({frontNode->right, hd + 1}); // right child has horizontal distance +1
        }

        // map is sorted by HD ascending, so iterating it directly gives left-to-right view order
        for(auto it : m) {
            ans.push_back(it.second);
        }
        return ans; // return the bottom view nodes in order of their horizontal distances
    }
};