#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // Pre-order DFS, visiting LEFT before right. At each level, the FIRST node this reaches is
        // the leftmost node at that level, so `ans.size() == level` (meaning this level hasn't
        // been recorded yet) catches exactly that first arrival. Any later arrival at the same
        // level (from deeper in the left subtree, or from the right subtree) is skipped since
        // ans.size() has already grown past that level's index.
        vector<int> leftView(Node* root) {
            vector<int> ans;
            solve(root, ans, 0);
            return ans;
        }

        void solve(Node* root, vector<int> &ans, int level) {
            if(!root)
                return;

            if(ans.size() == level) // first time visiting this level
                ans.push_back(root->data);
            solve(root->left, ans, level + 1);
            solve(root->right, ans, level + 1);
        }
};