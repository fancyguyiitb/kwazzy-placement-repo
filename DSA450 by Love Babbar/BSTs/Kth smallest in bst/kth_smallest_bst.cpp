#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Inorder traversal of a BST visits values in ASCENDING order, so the k-th node visited is
    // exactly the k-th smallest value — no sorting needed, the tree's own structure does it.
    int kthSmallest(Node *root, int k) {
        int ans = -1, cnt = 0;
        solve(root, k, cnt, ans);
        return ans;
    }

    void solve(Node* root, int k, int &cnt, int &ans) {
        if(!root)
            return;
        //L
        solve(root->left, k, cnt, ans);
        //N
        ++cnt;
        if(cnt == k) {
            ans = root->data;
            return;
        }
        //R
        solve(root->right, k, cnt, ans);
    }
};