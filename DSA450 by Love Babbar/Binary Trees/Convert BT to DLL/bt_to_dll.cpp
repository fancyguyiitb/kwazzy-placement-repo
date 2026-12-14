class Solution {
public:
    // Converts a BST in place into a sorted doubly linked list (reusing `left` as the "prev"
    // pointer and `right` as the "next" pointer), using Morris inorder traversal so no extra
    // O(h) stack/recursion space is needed. The tricky part: `curr->left` is overwritten with the
    // DLL back-pointer in BOTH places below, but only ever AFTER that node's left subtree has
    // already been fully traversed and converted — so the original tree-structure pointer is
    // never needed again once it gets repurposed as the DLL link.
    Node* treeToDLL(Node* root) {
        if(!root)
            return nullptr;

        Node* curr = root;
        Node* prev = nullptr;
        Node* head = nullptr;

        while(curr) {

            // No left subtree
            if(!curr->left) {

                // First node in inorder
                if(!head)
                    head = curr;

                // Connect previous node <-> current node
                if(prev) {
                    prev->right = curr;
                    curr->left = prev;
                }

                prev = curr;
                curr = curr->right;
            }

            // Left subtree exists
            else {
                Node* pred = curr->left;

                // Find inorder predecessor
                while(pred->right && pred->right != curr)
                    pred = pred->right;

                // Create Morris thread
                if(!pred->right) {
                    pred->right = curr;
                    curr = curr->left;
                }

                // Thread already exists -> second visit
                else {
                    pred->right = nullptr;

                    if(!head)
                        head = curr;

                    if(prev) {
                        prev->right = curr;
                        curr->left = prev;
                    }

                    prev = curr;
                    curr = curr->right;
                }
            }
        }

        // Last node should have no right pointer
        if(prev)
            prev->right = nullptr;

        return head;
    }
};