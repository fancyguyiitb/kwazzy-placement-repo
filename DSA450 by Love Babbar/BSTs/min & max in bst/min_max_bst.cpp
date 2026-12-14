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
        // BST property: the maximum value is always the rightmost node (keep going right as far
        // as possible), and the minimum is always the leftmost node. No comparisons needed beyond
        // "does a child exist" — the tree's own ordering invariant does all the work.
        // NOTE: assumes `root` is non-null (an empty BST has no defined min/max); the caller is
        // expected to guarantee this, matching this problem's usual contract.
        int maxInBST(Node* root) {
            Node* curr = root;
            while(curr->right)
                curr = curr->right;
            return curr->data;
        }

        int minInBST(Node* root) {
            Node* curr = root;
            while(curr->left)
                curr = curr->left;
            return curr->data;
        }
};