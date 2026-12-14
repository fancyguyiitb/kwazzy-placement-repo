#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Pushes a node and its entire left spine onto the stack — standard "iterative inorder"
    // setup. The stack top is always the smallest not-yet-visited value in this subtree.
    void pushLeft(Node* root, stack<Node*>& s) {
        while (root) {
            s.push(root);
            root = root->left;
        }
    }

    // Mirror of pushLeft: pushes a node and its right spine — the stack top is always the
    // LARGEST not-yet-visited value (iterative REVERSE inorder).
    void pushRight(Node* root, stack<Node*>& s) {
        while (root) {
            s.push(root);
            root = root->right;
        }
    }

    // Two-pointer technique (like "2 Sum on a sorted array"), but walking two BSTs' inorder
    // sequences simultaneously instead of materializing them into arrays first: s1's top is the
    // smallest unvisited value in tree1 (moving forward = increasing), s2's top is the largest
    // unvisited value in tree2 (moving forward = decreasing).
    int countPairs(Node* root1, Node* root2, int x) {
        if (!root1 || !root2) return 0;

        stack<Node*> s1, s2;

        // Inorder  -> smallest first
        pushLeft(root1, s1);

        // Reverse inorder -> largest first
        pushRight(root2, s2);

        int count = 0;

        while (!s1.empty() && !s2.empty()) {
            Node* n1 = s1.top();
            Node* n2 = s2.top();

            int sum = n1->data + n2->data;

            if (sum == x) {
                count++;

                s1.pop();
                s2.pop();

                // BUG FIX: this was `pushLeft(root1->right, s1)` (missing semicolon — compile
                // error — AND using `root1`/`root2`, the fixed roots of the ENTIRE trees, instead
                // of `n1`/`n2`, the node that was just matched). Using root1->right every time
                // would re-push the whole right subtree of the original root on every match,
                // completely derailing the two-pointer walk instead of just advancing it one step.
                // Move BST1 to next larger value
                pushLeft(n1->right, s1);

                // Move BST2 to next smaller value
                pushRight(n2->left, s2);
            }
            else if (sum < x) {
                // Need a bigger sum -> advance the SMALLER pointer (n1) to the next-larger value
                s1.pop();
                pushLeft(n1->right, s1);
            }
            else {
                // Need a smaller sum -> advance the LARGER pointer (n2) to the next-smaller value
                s2.pop();
                pushRight(n2->left, s2);
            }
        }

        return count;
    }
};