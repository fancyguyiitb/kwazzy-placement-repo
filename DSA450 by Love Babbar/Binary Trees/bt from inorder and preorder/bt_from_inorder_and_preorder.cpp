#include <bits/stdc++.h>
using namespace std;

/* Structure of a Tree Node
class Node {
public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    // Preorder is [ROOT, left subtree, right subtree] — so scanning preorder forward gives nodes
    // in exactly ROOT, left, right order already. `idx` walks forward through preorder, always
    // pointing at "the next node to be built" (always a root, of some subtree).
    Node *buildTree(vector<int> &inorder, vector<int> &preorder) {
        int idx = 0;
        return solve(idx, inorder, preorder, 0, inorder.size() - 1);
    }

    Node* solve(int &idx, vector<int> &in, vector<int> &pre, int start, int end) {
        if(idx >= in.size() || start > end)
            return nullptr;

        int el = pre[idx++]; // the current root (preorder lists root before its subtrees)
        Node* root = new Node(el);
        // el's position in inorder splits [start, elIndex-1] = left subtree, [elIndex+1, end] = right subtree
        int elIndex = find(in.begin(), in.end(), el) - in.begin();

        // LEFT built before RIGHT here, matching preorder's natural scan order (root, left,
        // right) — unlike the postorder variant, no order-reversal trick is needed
        root->left = solve(idx, in, pre, start, elIndex - 1);
        root->right = solve(idx, in, pre, elIndex + 1, end);

        return root;
    }

};