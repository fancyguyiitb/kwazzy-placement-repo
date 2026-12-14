class Solution {
public:
    // Flattens a BST into a singly linked list (only `right` is used as "next"; `left` is
    // explicitly nulled on every node) via Morris inorder traversal, so no recursion stack is
    // needed. A dummy head sidesteps the usual "is this the first node?" check seen in
    // "Convert BT to DLL" — `prev` always has somewhere valid to point from, starting at `dummy`.
    Node* flattenBST(Node* root) {

        Node* dummy = new Node(-1);
        Node* prev = dummy;

        Node* curr = root;

        while(curr) {

            // No left subtree
            if(!curr->left) {

                // Process curr in inorder
                prev->right = curr;
                curr->left = nullptr;
                prev = curr;

                curr = curr->right;
            }

            // Left subtree exists
            else {

                // Find inorder predecessor
                Node* pred = curr->left;

                while(pred->right && pred->right != curr)
                    pred = pred->right;

                // First time visiting curr
                if(!pred->right) {
                    pred->right = curr;   // Morris thread
                    curr = curr->left;
                }

                // Second time visiting curr
                else {
                    pred->right = nullptr; // Remove thread

                    // Process curr in inorder
                    prev->right = curr;
                    curr->left = nullptr;
                    prev = curr;

                    curr = curr->right;
                }
            }
        }

        // Last node should point to nullptr
        prev->right = nullptr;

        Node* head = dummy->right;
        delete dummy;

        return head;
    }
};