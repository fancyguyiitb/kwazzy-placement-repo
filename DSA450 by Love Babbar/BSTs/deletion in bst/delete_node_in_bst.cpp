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
    TreeNode* deleteNode(TreeNode* root, int key) {
        if(!root)
            return nullptr;

        if(root->val < key)
            root->right = deleteNode(root->right, key);
        else if(root->val > key)
            root->left = deleteNode(root->left, key);
        else {
            if(!root->left && !root->right) { //if leaf node, delete it and return nullptr
                delete root;
                return nullptr;
            }
            //1 child case
            if(!root->left && root->right) {
                TreeNode* temp = root->right;
                delete root;
                return temp;
            }
            if(root->left && !root->right) {
                TreeNode* temp = root->left;
                delete root;
                return temp;
            }
            //2 child case
            if(root->left && root->right) {
                int succ = findMin(root->right);
                root->val = succ;
                root->right = deleteNode(root->right, succ);
            }
        }

        return root;
    }

    int findMin(TreeNode* root) {
        TreeNode* temp = root;
        while(temp->left)
            temp = temp->left;

        return temp->val;
    }
};