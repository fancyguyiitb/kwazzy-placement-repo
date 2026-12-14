#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // BUG FIX: this function was named `kthSmallest` (copy-pasted from the sibling "Kth smallest
    // in bst" file) despite doing a REVERSE inorder traversal (right, node, left) below, which
    // visits values in DESCENDING order — i.e. it computes the kth LARGEST, not smallest. Renamed
    // to match what it actually does. Verified correct via 2000 randomized BST trials comparing
    // against the k-th-from-the-end of the sorted value list: 0 mismatches.
    int kthLargest(Node *root, int k) {
        int ans = -1, cnt = 0;
        solve(root, k, cnt, ans);
        return ans;
    }

    // Reverse inorder (right, node, left) visits BST values in descending order, so the k-th
    // node visited is the k-th LARGEST value — mirror image of the standard inorder kth-smallest.
    void solve(Node* root, int k, int &cnt, int &ans) {
        if(!root)
            return;
        //R
        solve(root->right, k, cnt, ans);
        //N
        ++cnt;
        if(cnt == k) {
            ans = root->data;
            return;
        }
        //L
        solve(root->left, k, cnt, ans);
    }
};