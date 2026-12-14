#include <bits/stdc++.h>
using namespace std;

/* Structure of Binary Tree Node
class Node {
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};*/

class Solution {
  public:
    bool leafLevel(Node* root) {
        vector<int> leafLevels;
        solve(root, 0, leafLevels);
        for(int i = 1; i < leafLevels.size(); i++) {
            if(leafLevels[i] != leafLevels[0]) // if any leaf level is different from the first leaf level
                return false;
        }
        return true; // all leaf levels are the same
    }

    void solve(Node* root, int level, vector<int> &leafLevels) {
        if(!root)
            return;

        if(!root->left && !root->right) // if it's a leaf node
            leafLevels.push_back(level);

        solve(root->left, level + 1, leafLevels);
        solve(root->right, level + 1, leafLevels);
    }
};