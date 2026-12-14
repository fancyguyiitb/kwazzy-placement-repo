#include <bits/stdc++.h>
using namespace std;

/* Structure of a Binary Search Tree node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    // BUG FIX: `minVal`/`maxVal` were `int`, and `root->data - 1` / `root->data + 1` overflow
    // when `root->data` is INT_MIN or INT_MAX respectively, wrapping around to the opposite end
    // of the int range. Confirmed via a compiled test: a node with value INT_MAX that has ANY
    // right child should always be invalid (no int can exceed INT_MAX), but the overflowed bound
    // (INT_MAX + 1 wraps to INT_MIN) made the check pass trivially, incorrectly reporting such a
    // tree as a valid BST. Fixed by widening the bounds to `long long`, so `root->data ± 1` never
    // overflows regardless of `root->data`'s value.
    bool isBST(Node* root) {
        // code here
        return solve(root, LLONG_MIN, LLONG_MAX);
    }

    bool solve(Node* root, long long minVal, long long maxVal) {
        if(!root)
            return true;

        if(root->data < minVal || root->data > maxVal)
            return false;

        bool left = solve(root->left, minVal, (long long)root->data - 1);
        bool right = solve(root->right, (long long)root->data + 1, maxVal);

        return left && right;
    }
};