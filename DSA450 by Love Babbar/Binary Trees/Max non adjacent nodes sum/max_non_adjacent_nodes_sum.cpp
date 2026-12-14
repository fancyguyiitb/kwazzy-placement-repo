#include <bits/stdc++.h>
using namespace std;

/*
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
    int getMaxSum(Node *root) {
        auto ans = solve(root);
        return max(ans.first, ans.second); //because at the root we can either take or not take the root node, so we return the max of both
    }

    pair<int, int> solve(Node* root) {
        if(!root)
            return {0, 0}; // {max sum including this node, max sum excluding this node}

        auto leftAns = solve(root->left);
        auto rightAns = solve(root->right);

        int incl = root->data + leftAns.second + rightAns.second; // if we include this node, we cannot include its children
        int excl = max(leftAns.first, leftAns.second) + max(rightAns.first, rightAns.second); // if we exclude this node, we can choose to include or exclude its children, so we take the max of both for each child

        return {incl, excl};
    }
};