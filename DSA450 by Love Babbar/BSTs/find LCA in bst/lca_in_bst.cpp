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
        // BST property makes LCA much simpler than in a general binary tree (compare to
        // "Find lca in bt", which needs a full post-order search): the LCA is the first node
        // encountered, walking down from the root, whose value falls BETWEEN n1 and n2 — that's
        // exactly the point where the search path to n1 and the search path to n2 diverge.
        // If both targets are smaller than the current node, both live in the left subtree (so
        // recurse left); if both are larger, both live in the right subtree; otherwise (one on
        // each side, or the current node IS one of the targets) this node is the split point.
        Node* lca(Node* root, int n1, int n2) {
            if(!root)
                return nullptr;

            if(root->data > n1 && root->data > n2)
                return lca(root->left, n1, n2);
            if(root->data < n1 && root->data < n2)
                return lca(root->right, n1, n2);

            return root;
        }
};