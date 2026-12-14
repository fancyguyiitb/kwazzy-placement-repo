#include <bits/stdc++.h>
using namespace std;

/* Structure of Tree Node
class Node {
  public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/
class Solution {
  public:
    // Counts downward-only paths (parent -> ... -> descendant, not necessarily starting at root
    // or ending at a leaf) whose sum equals k. `path` holds the root-to-current-node chain of
    // values, maintained with backtracking (push on entry, pop on exit) as DFS descends/returns.
    int countAllPaths(Node *root, int k) {
        vector<int> path;
        int ans = 0;
        solve(root, k, path, ans);
        return ans;
    }

    void solve(Node* root, int k, vector<int> &path, int &ans) {
        if(!root)
            return;

        path.push_back(root->data);

        // every downward path ENDING at the current node corresponds to some suffix of `path`
        // (starting at some ancestor, or at `root` itself, and ending here). Walking backward
        // from the end and accumulating `sum` checks every one of those suffixes in O(depth)
        // time, counting any that sum to exactly k.
        for(int i = path.size() - 1, sum = 0; i >= 0; --i) {
            sum += path[i];
            if(sum == k)
                ++ans;
        }

        //recursively call for left and right subtrees
        solve(root->left, k, path, ans);
        solve(root->right, k, path, ans);

        //backtrack: remove this node before returning to the parent, so siblings' paths don't see it
        path.pop_back();
    }
};