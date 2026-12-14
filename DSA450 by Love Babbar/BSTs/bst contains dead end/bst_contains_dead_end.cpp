/* Tree Node structure
class Node
{
    int data;
    struct Node *left;
    struct Node *right;

    Node(int x){
        data = x;
        left = right = nullptr;
    }
};*/

class Solution {
  public:
    // A "dead end" is a leaf node where NO new node could legally be inserted as its child,
    // assuming values are positive integers (>= 1). At any node, [low, high] is the range of
    // values that COULD still be placed at this position without breaking the BST property —
    // that range narrows at every step (a left move caps the upper bound at parent.data-1, a
    // right move raises the lower bound to parent.data+1). A leaf is dead exactly when its own
    // value is the ONLY value left in its range (low == high) — there's no room on either side
    // to insert a child (one fewer value below it, one more above, and both are out of bounds).
    bool isDeadEnd(Node *root) {
        // Code here
        return solve(root, 1, INT_MAX);
    }

    bool solve(Node* root, int low, int high) {
        if(!root)
            return false;

        if(!root->left && !root->right && low == high)
            return true;

        bool leftAns = solve(root->left, low, root->data - 1);
        bool rightAns = solve(root->right, root->data + 1, high);

        return leftAns || rightAns;
    }
};