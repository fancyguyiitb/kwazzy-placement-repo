/* BST Node Structure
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
    // A BST's inorder traversal is always sorted, regardless of how skewed/unbalanced the tree
    // is — so flattening to a sorted array first, then rebuilding, discards the original
    // (possibly bad) shape entirely and replaces it with a fresh, provably balanced one.
    Node* balanceBST(Node* root) {
        vector<int> in;
        inorder(root, in);

        return buildTree(in, 0, in.size() - 1);
    }

    // Always picks the MIDDLE element of the current range as the root, so the left and right
    // halves are as close to equal size as possible at every level — this is what guarantees the
    // resulting tree has height O(log n) regardless of the input order.
    Node* buildTree(vector<int> &in, int start, int end) {
        //range collapsed, return nullptr
        if(start > end)
            return nullptr;

        int mid = start + (end - start) / 2;

        Node* root = new Node(in[mid]);

        root->left = buildTree(in, start, mid - 1);
        root->right = buildTree(in, mid + 1, end);

        return root;
    }
    
    void inorder(Node* root, vector<int> &in) {
        if(!root)
            return;
        inorder(root->left, in);
        in.push_back(root->data);
        inorder(root->right, in);
    }
};