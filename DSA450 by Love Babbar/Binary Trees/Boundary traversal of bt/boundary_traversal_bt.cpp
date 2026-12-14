#include <bits/stdc++.h>
using namespace std;

/* Node Structure
class Node {
  public:
    int data;
    Node* left, *right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    // Boundary = root + left boundary (top->bottom, non-leaf) + all leaves (left->right) +
    // right boundary (bottom->top, non-leaf). Each of the 3 helpers below only ever adds NON-LEAF
    // nodes except leafView, so no node is ever double-counted between them.
    vector<int> boundaryTraversal(Node *root) {
        if(!root)
            return {};
        if(isLeaf(root))
            return {root->data};

        vector<int> ans;
        ans.push_back(root->data);

        // all left nodes, except leaf nodes (left view of bt)
        leftView(root->left, ans);

        //all leaf nodes
        leafView(root, ans);

        //all right nodes, except root (so dont send it), in reverse
        vector<int> right;
        rightView(root->right, right);
        reverse(right.begin(), right.end());

        //copy all values into ans vector
        for(int el : right)
            ans.push_back(el);

        return ans;

    }

    bool isLeaf(Node* root) {
        return root->left == nullptr && root->right == nullptr;
    }

    // Walks down from `root` always preferring the left child, falling back to the right child
    // only when there's no left child — this is what correctly traces the left boundary even on a
    // path that has to jut rightward around a missing left child, rather than only walking
    // node->left->left->... which would miss nodes. Leaves are skipped (isLeaf check) since
    // leafView already collects every leaf, left-to-right, in the correct overall position.
    void leftView(Node* root, vector<int> &ans) {
        //return for null and leaf nodes
        if(!root)
            return;
        //left view doesnt necessarily mean left boundary
        Node* curr = root;
        while(curr) {
            if(!isLeaf(curr))
                ans.push_back(curr->data);
            if(curr->left)
                curr = curr->left;
            else
                curr = curr->right;
        }
    }

    // Standard left-to-right DFS over the WHOLE tree, collecting only leaves — this naturally
    // produces leaves in left-to-right order regardless of how deep or unbalanced the tree is.
    void leafView(Node* root, vector<int> &ans) {
        //return for null and leaf nodes
        if(!root)
            return;

        if(isLeaf(root))
            ans.push_back(root->data);

        leafView(root->left, ans);
        leafView(root->right, ans);
    }

    // Mirror of leftView: walks down always preferring the right child. Collected top->bottom here,
    // then reversed by the caller to get the required bottom->top order for the right boundary.
    void rightView(Node* root, vector<int> &ans) {
        //return for null and leaf nodes
        if(!root)
            return;

        Node* curr = root;
        while(curr) {
            if(!isLeaf(curr))
                ans.push_back(curr->data);
            if(curr->right)
                curr = curr->right;
            else
                curr = curr->left;
       }
    }
};