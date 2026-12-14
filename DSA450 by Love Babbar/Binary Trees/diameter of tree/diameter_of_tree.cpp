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
        // Diameter = number of nodes on the longest path between any two nodes (not necessarily
        // through the root). The naive approach recomputes height repeatedly (O(n) per node,
        // O(n^2) total) — this version computes diameter AND height together in a single O(n)
        // post-order pass, since height is needed at every node anyway to evaluate "diameter
        // through this node".
        int diameter(Node* root) {
            return diameterHelper(root).first;
        }

        // returns {diameter of this subtree, height of this subtree} together
        pair<int, int> diameterHelper(Node* root) {
            if(!root)
                return {0, 0};

            auto left = diameterHelper(root->left);
            auto right = diameterHelper(root->right);

            int op1 = 1 + left.second + right.second; // Diameter passing through the root
            int op2 = left.first; // Diameter in the left subtree
            int op3 = right.first; // Diameter in the right subtree

            // the true diameter might not pass through the root at all — it could be entirely
            // within one subtree — so all 3 candidates must be compared, not just op1
            int diameter = max({op1, op2, op3});
            int height = 1 + max(left.second, right.second); // Height of the current node
            return {diameter, height};
        }

};