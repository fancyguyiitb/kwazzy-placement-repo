#include <bits/stdc++.h>
using namespace std;

/* Definition for Node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/

class Solution {
  public:
    // Find the ancestor that is k levels above the node with value `node`.
    int kthAncestor(Node *root, int k, int node) {
        Node* ans = solve(root, k, node);

        if(!ans || k > 0) //if ans is nullptr or k is still greater than 0, it means we didn't find the kth ancestor
            return -1;

        return ans->data;
    }

    // Post-order search: find `node` first (k untouched at that point, since we're AT it, 0 levels
    // up). Then, as the recursion unwinds back up the call stack toward the root, decrement k once
    // per level climbed. The moment k hits 0, the current `root` IS the kth ancestor — return it
    // and stop decrementing further (further unwinding just passes that same answer straight up
    // unchanged). `k` is passed by reference so every level shares the same running countdown.
    Node* solve(Node* root, int &k, int node) {
        if(!root)
            return nullptr;

        if(root->data == node)
            return root; // found the target itself: 0 ancestors climbed so far

        Node* left = solve(root->left, k, node);

        if(left) {
            --k; // climbed one more level toward the root

            if(k == 0)
                return root; // this level IS the kth ancestor

            return left; // keep propagating the already-found answer upward
        }

        // only check the right subtree if the target wasn't found on the left
        Node* right = solve(root->right, k, node);

        if(right) {
            --k;

            if(k == 0)
                return root;

            return right;
        }

        return nullptr; // target not found in this subtree at all
    }
};
