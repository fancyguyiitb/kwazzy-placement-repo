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
    // A tree is symmetric if its left subtree is a mirror image of its right subtree.
    bool isSymmetric(TreeNode* root) {
        //singular tree is symmetric!
        if(!root || (!root->left && !root->right))
            return true;

        return solve(root->left, root->right);
    }

    //boolea function to check if two trees are mirror of each other or not
    bool solve(TreeNode* root1, TreeNode* root2) {
        //if both simultaneously null, return true
        if(!root1 && !root2)
            return true;

        if((!root1 && root2) || (root1 && !root2))
            return false;

        // Two trees are mirrors of each other when: their roots match, AND root1's left mirrors
        // root2's right (the "outer" pair), AND root1's right mirrors root2's left (the "inner"
        // pair) — this crossed pairing is what distinguishes a mirror check from a plain
        // same-tree/identical-structure check (which would instead compare left-left, right-right).
        return (root1->val == root2->val) && solve(root1->left, root2->right) && solve(root1->right, root2->left);
    }
};