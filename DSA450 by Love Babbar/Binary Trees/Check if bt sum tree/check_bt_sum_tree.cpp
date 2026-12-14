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
    // A "sum tree" is a tree where every non-leaf node's value equals the sum of the values in
    // its left and right subtrees. Every leaf (and the empty tree) trivially counts as a sum tree.
    bool isSumTree(Node* node) {
        return solve(node).first;
    }

    // solve(root) returns {is this subtree a sum tree, total sum of values in this subtree}.
    // Checking "is a sum tree" needs each subtree's TOTAL SUM anyway (to compare against the
    // parent's value), so both are computed together in a single O(n) post-order pass instead of
    // calling a separate sum() helper at every node (which would be O(n^2)).
    pair<bool, int> solve(Node* root) {
        if(!root)
            return {true, 0}; // An empty tree is a sum tree with sum 0

        if(!root->left && !root->right)
            return {true, root->data}; // A leaf node is a sum tree with sum equal to its value

        auto leftAns = solve(root->left);
        auto rightAns = solve(root->right);

        // root is a valid sum node only if its value equals the combined sum of both subtrees
        // AND both subtrees are themselves valid sum trees (a wrong leftAns/rightAns.first poisons
        // the whole subtree even if the totals happen to add up)
        bool ans = root->data == leftAns.second + rightAns.second && leftAns.first && rightAns.first;
        int sum = root->data + leftAns.second + rightAns.second; // Total sum of the subtree rooted at this node

        return {ans, sum};
    }
};