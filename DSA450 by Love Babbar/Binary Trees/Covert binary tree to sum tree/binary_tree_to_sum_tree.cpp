#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class Solution {
  public:
    // Converts the tree in place so every node's value becomes the sum of all values in its
    // ORIGINAL left and right subtrees (excluding itself).
    void toSumTree(Node *root) {
        solve(root);
    }

    // solve(root) returns the sum of the ORIGINAL (pre-conversion) subtree rooted at `root` — this
    // return value is what the PARENT needs to correctly compute its own new value, since
    // root->data gets overwritten below and would otherwise lose the original currVal contribution.
    int solve(Node* root) {
        if(!root)
            return 0;

        int currVal = root->data;

        // leftSum/rightSum are each the ORIGINAL total of their respective subtree, returned by the
        // recursive calls before those subtrees' own values got overwritten
        int leftSum = solve(root->left);
        int rightSum = solve(root->right);

        root->data = leftSum + rightSum;

        return currVal + root->data; // Return the sum of the original value and the new value
    }
};