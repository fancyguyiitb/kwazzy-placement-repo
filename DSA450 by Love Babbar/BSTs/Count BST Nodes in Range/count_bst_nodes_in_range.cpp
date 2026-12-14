#include <bits/stdc++.h>
using namespace std;

/* Binary Tree Node Structure
class Node {
  public:
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};
*/

class Solution {
  public:
    // BST property lets whole subtrees be pruned without visiting them: if the current node's
    // value is already below `l`, its entire LEFT subtree (even smaller values) can't contain
    // anything in range either, so only the right subtree needs checking — and symmetrically for
    // a value above `h`. Only when the current value IS in range does the search need to explore
    // both sides (since values on either side could still fall within [l, h]).
    int getCount(Node *root, int l, int h) {
        if(!root)
            return 0;

        if(root->data >= l && root->data <= h)
            return 1 + getCount(root->left, l, h) + getCount(root->right, l, h); //if root's value is in range, count it and check both subtrees

        else if(root->data < l) // if root's value is less than l, then only right subtree can have nodes in range
            return getCount(root->right, l, h);

        return getCount(root->left, l, h); // if root's value is greater than h, then only left subtree can have nodes in range
    }
};