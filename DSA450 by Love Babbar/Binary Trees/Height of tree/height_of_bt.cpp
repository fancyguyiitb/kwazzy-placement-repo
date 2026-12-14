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
    // Height here = number of nodes on the longest root-to-leaf path (a single leaf node has
    // height 1, matching the `1 + ...` below with both children at height 0).
    int height(Node* node) {
        if (node == nullptr) {
            return 0; // Base case: height of an empty tree is 0
        }

        // Recursively calculate the height of left and right subtrees
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        // The height of the current node is 1 + max of left and right subtree heights
        // (take the taller subtree, since height measures the LONGEST path, then add 1 for this node)
        return 1 + max(leftHeight, rightHeight);
    }
};