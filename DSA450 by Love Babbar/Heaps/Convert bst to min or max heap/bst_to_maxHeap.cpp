class Solution {
    public:
        void convertToMaxHeap(Node* root) {
            //approach: in-order traversal of bst gives us a sorted array, then we can build a max heap from the sorted array using preorder traversal. 

            //since bst is already a complete tree, we can just populate it using preorder traversal.
            vector<int> inorder;
            inorderTraversal(root, inorder);
            int index = inorder.size() - 1;
            preorderTraversal(root, inorder, index);
        }

        void inorderTraversal(Node* root, vector<int>& inorder) {
            if(!root)
                return;
            inorderTraversal(root->left, inorder);
            inorder.push_back(root->data);
            inorderTraversal(root->right, inorder);
        }

        void preorderTraversal(Node* root, vector<int>& inorder, int& index) {
            if(!root)
                return;
            root->data = inorder[index--];
            preorderTraversal(root->left, inorder, index);
            preorderTraversal(root->right, inorder, index);
        }
    };

    //N > L && N > R && R > L => N > R > L