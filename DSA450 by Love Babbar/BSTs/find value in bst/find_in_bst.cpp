#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // BST property lets the search discard an entire subtree at every step: if target is
        // smaller than the current node, it can only exist (if at all) in the left subtree, and
        // likewise for the right — no need to check both sides like a plain binary tree search would.
        bool findInBST(Node* root, int target) {
            if(!root)
                return false;

            if(root->data == target)
                return true;

            if(target < root->data)
                return findInBST(root->left, target);

            return findInBST(root->right, target);
        }
};