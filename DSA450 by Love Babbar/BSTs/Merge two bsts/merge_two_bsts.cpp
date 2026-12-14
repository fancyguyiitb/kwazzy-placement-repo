/* Structure of a Binary Search Tree node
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
}; */

class Solution {
  public:
    // BUG FIX: the private list-merge helper below was ALSO named `merge(Node*, Node*)` — in
    // C++, two member functions can't be overloaded on return type alone with identical parameter
    // types, so this was a straight-up redeclaration conflict that fails to compile (confirmed via
    // g++: "cannot be overloaded with..."). Renamed the helper to `mergeLists` to resolve it.
    vector<int> merge(Node *r1, Node *r2) {
        //brute: create two arrays, merge, create and return new tree
        //optimal: convert to LL, create tree and return inorder

        //convert BTs to singualr LLs
        Node* head1 = nullptr, *tail1 = nullptr;
        Node* head2 = nullptr, *tail2 = nullptr;

        bstToLL(r1, tail1, head1);
        bstToLL(r2, tail2, head2);

        //merge the two sorted LLS
        Node* merged = mergeLists(head1, head2);

        //convert the merged LL to bst
        int nodes = countNodes(merged);

        Node* newRoot = sortedLLtoBST(merged, nodes);

        vector<int> in;
        inorder(newRoot, in);
        return in;
    }

    // BUG FIX: this used `n` throughout, but the parameter is named `nodes` — `n` is undeclared
    // (confirmed compile error: "'n' was not declared in this scope"). Renamed all uses to `nodes`.
    // Builds a height-balanced BST from a sorted singly linked list in O(nodes) by recursing on
    // the LEFT half first (which also advances `head` — passed by reference — past everything it
    // consumes), so by the time `head` is used as "the current root", it's already pointing at
    // the correct next unconsumed node.
    Node* sortedLLtoBST(Node* &head, int nodes) {
        if(nodes <= 0 || !head)
            return nullptr;

        Node* left = sortedLLtoBST(head, nodes/2);

        Node* root = head;
        head = head->right;

        root->left = left;
        root->right = sortedLLtoBST(head, nodes - nodes/2 - 1);

        return root;
    }
    
    int countNodes(Node* head) {
        int count = 0;
        Node* curr = head;
        while(curr) {
            ++count;
            curr = curr->right;
        }
        return count;
    }
    
    // Standard merge-two-sorted-lists; renamed from `merge` to `mergeLists` (see bug-fix note on
    // the public `merge` above) since C++ can't overload on return type alone.
    Node* mergeLists(Node* l1, Node* l2) {
        if(!l1)
            return l2;
        if(!l2)
            return l1;
            
        Node* p1 = l1, *p2 = l2;
        Node* dummy = new Node(-1);
        Node* tail = dummy;
            
        while(p1 && p2) {
            if(p1->data <= p2->data) {
                tail->right = p1;
                p1 = p1->right;
            }
            else {
                tail->right = p2;
                p2 = p2->right;
            }
            tail = tail->right;
        }
        
        tail->right = p1 ? p1 : p2;
        
        return dummy->right;
    }
    
    // Converts a BST into a sorted singly linked list in place via inorder traversal, reusing
    // `right` as the "next" pointer. `prev`/`head` are threaded through by reference across the
    // whole recursion (not just one call), so they correctly carry state between left and right
    // subtree visits.
    void bstToLL(Node* root, Node* &prev, Node* &head) {
        if(!root)
            return;

        bstToLL(root->left, prev, head);

        if(!prev)
            head = root; // first node visited (leftmost) becomes the list's head

        else {
            prev->right = root; // link the previous node to this one
            root->left = nullptr; // BUG FIX: missing semicolon here — compile error
        }
        prev = root;

        // BUG FIX: this recursed into `root->left` a SECOND time instead of `root->right`. An
        // inorder traversal is left-node-right; recursing left again here means the right
        // subtree is never visited at all, so the resulting "list" silently drops every node in
        // every right subtree throughout the tree.
        bstToLL(root->right, prev, head);
    }
    
    void inorder(Node* root, vector<int> &in) {
        if(!root)
            return;
        inorder(root->left, in);
        in.push_back(root->data);
        inorder(root->right, in);
    }
};