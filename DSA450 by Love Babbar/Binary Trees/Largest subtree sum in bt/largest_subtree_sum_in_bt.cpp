#include <bits/stdc++.h>
using namespace std;
/* structure of binary tree node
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
    // Post-order pass: each subtree's total sum is needed anyway (to report up to its parent), so
    // computing "sum of this subtree" and "best sum seen so far" together in one O(n) pass avoids
    // the O(n^2) trap of a separate sum() call at every node.
    int maxSubtreeSum(Node* root) {
        int sum = 0;
        int maxSum = INT_MIN;
        solve(root, sum, maxSum);
        return maxSum;
    }

    // Returns the sum of the subtree rooted at `root` (and updates maxSum as a side effect).
    // Note: the `sum` reference parameter is only ever written, never read — solve's own return
    // value already carries the subtree sum back to the caller, so `sum` is effectively redundant
    // (harmless, just unused output).
    int solve(Node* root, int &sum, int &maxSum) {
        if(!root)
            return 0;

        int leftAns = solve(root->left, sum, maxSum);
        int rightAns = solve(root->right, sum, maxSum);

        sum = root->data + leftAns + rightAns;
        maxSum = max(maxSum, sum);

        return sum;
    }
};