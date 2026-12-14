/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        //recursively swap left and right pointers and return root;

        //base case: null roots and leaf nodes remain the same
        if(!root || (!root->left && !root->right))
            return root;

        swap(root->left, root->right);

        // recurse into the (now-swapped) children — this must happen AFTER the swap above, since
        // root->left/root->right have already been flipped by the time these calls run
        if(root->left)
            invertTree(root->left);
        if(root->right)
            invertTree(root->right);

        return root;
    }
};