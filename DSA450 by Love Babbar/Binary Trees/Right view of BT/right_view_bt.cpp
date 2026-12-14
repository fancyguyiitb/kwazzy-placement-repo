#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // Mirror of "Left view of BT": pre-order DFS visiting RIGHT before left, so the first node
        // reached at each level is the rightmost node at that level.
        vector<int> rightView(Node* root) {
            vector<int> ans;
            solve(root, ans, 0);
            return ans;
        }

        void solve(Node* root, vector<int> &ans, int level) {
            if(!root)
                return;

            if(ans.size() == level) // first time visiting this level
                ans.push_back(root->data);
            solve(root->right, ans, level + 1);
            solve(root->left, ans, level + 1);

        }
};