#include <bits/stdc++.h>
using namespace std;
/* The Node structure is
struct Node
{
    int data;
    struct Node *left;
    struct Node *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};
*/
class Solution {
  public:
    // Unlike "Convert normal bst to balanced bst" (which rebuilds the TREE STRUCTURE but keeps
    // the same values), this problem keeps the original tree's SHAPE unchanged and instead
    // reassigns which VALUE goes in which node. Collect all values (in any order — the tree isn't
    // a BST yet, so an inorder walk here is just a convenient way to visit every node once),
    // sort them, then write the sorted values back in via an inorder walk — writing values back
    // in ascending inorder-visit-order is exactly what makes the result satisfy the BST property,
    // since inorder visit order IS what a BST's left-root-right ordering constraint describes.
    Node *binaryTreeToBST(Node *root) {
        //find inoder, sort and update the nodes
        vector<int> in;
        inorder(root, in);
        sort(in.begin(), in.end());
        int idx = 0;
        populate(root, in, idx);
        return root;
    }
    void inorder(Node* root, vector<int> &in) {
        if(!root)
            return;
        inorder(root->left, in);
        in.push_back(root->data);
        inorder(root->right, in);
    }
    // Writes the sorted values back into the tree in the SAME order they'll be inorder-visited —
    // since `in` is sorted, the node visited first gets the smallest value, and so on, which
    // directly establishes the BST ordering property across the (unchanged) existing tree shape.
    void populate(Node* root, vector<int> &in, int &idx) {
        if(!root)
            return;
        populate(root->left, in, idx);
        root->data = in[idx++];
        populate(root->right, in, idx);
    }
};