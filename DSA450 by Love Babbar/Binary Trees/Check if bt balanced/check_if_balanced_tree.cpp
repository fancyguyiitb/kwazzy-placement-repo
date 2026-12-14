#include <bits/stdc++.h>
using namespace std;

/* Structure of binary tree node
class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};*/

class Solution {
  public:
    // A tree is height-balanced if, for EVERY node, the heights of its left and right subtrees
    // differ by at most 1. Checking this naively (separate height() calls per node) is O(n^2) —
    // instead, balance and height are computed together in one O(n) post-order pass, same pattern
    // as "diameter of tree".
    bool isBalanced(Node* root) {
        return solve(root).first;
    }

    // solve(root) returns {is this subtree balanced, height of this subtree}.
    pair<bool, int> solve(Node* root) {
        //null case
        if(!root)
            return {true, 0};
        //leaf node/singular node
        if(!root->left && !root->right)
            return {true, 1};

        //recursive calls
        auto left = solve(root->left);
        auto right = solve(root->right);

        // this subtree is balanced only if BOTH children's subtrees are themselves balanced AND
        // their heights differ by at most 1 at this node
        bool ans = left.first && right.first && abs(left.second - right.second) <= 1;
        int height = 1 + max(left.second, right.second);

        return {ans, height};
    }
};