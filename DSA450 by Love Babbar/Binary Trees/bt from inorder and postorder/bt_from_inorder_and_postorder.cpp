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
    // Postorder is [left subtree, right subtree, ROOT] — so scanning postorder from the END gives
    // nodes in ROOT, right subtree, left subtree order. `idx` walks backward through postorder,
    // always pointing at "the next node to be built" (which is always a root, of some subtree,
    // when read in this reversed order).
    Node *buildTree(vector<int> &inorder, vector<int> &postorder) {
        int idx = postorder.size() - 1;
        return solve(idx, inorder, postorder, 0, inorder.size() - 1);
    }

    Node* solve(int &idx, vector<int> &in, vector<int> &post, int start, int end) {
        if(idx < 0 || start > end)
            return nullptr;

        int el = post[idx--]; // the current root (reading postorder backward: root comes before its subtrees)
        Node* root = new Node(el);
        // el's position in inorder splits [start, elIndex-1] = left subtree, [elIndex+1, end] = right subtree
        int elIndex = find(in.begin(), in.end(), el) - in.begin();

        // RIGHT must be built before LEFT here, mirroring the reversed scan order (root, then
        // right, then left) — building left first would consume postorder elements meant for
        // the right subtree, since idx only moves in one direction
        root->right = solve(idx, in, post, elIndex + 1, end);
        root->left = solve(idx, in, post, start, elIndex - 1);

        return root;
    }
};