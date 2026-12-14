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
        // Assumes both n1 and n2 exist somewhere in the tree. Post-order search: recurse into
        // both subtrees first, then decide what this node reports upward based on what came back.
        Node* lca(Node* root, int n1, int n2) {
            if(!root)
                return nullptr;

            // If the current node IS one of the targets, it reports itself upward — even if the
            // other target lives somewhere in its own subtree, this node is still the LCA (an
            // ancestor is considered its own descendant for LCA purposes)
            if(root->data == n1 || root->data == n2)
                return root;

            Node* leftLCA = lca(root->left, n1, n2);
            Node* rightLCA = lca(root->right, n1, n2);

            // Found a target on BOTH sides -> this node is where their paths split, i.e. the LCA
            if(leftLCA && rightLCA)
                return root;
            // Both targets (or the only one found so far) are on one side -> just pass that result up
            if(!leftLCA && rightLCA)
                return rightLCA;
            if(leftLCA && !rightLCA)
                return leftLCA;
            // Neither subtree contains either target
            return nullptr;
        }
};