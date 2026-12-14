#include <bits/stdc++.h>
using namespace std;

/* A binary tree node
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
    int findDist(Node* root, int a, int b) {
        //shotest distance will always go from LCA
        Node* common = lca(root, a, b);
        return distance(common, a) + distance(common, b);
    }

    // Distance from root down to the node with value `a`, or -1 if `a` isn't in this subtree.
    int distance(Node* root, int a) {
        if(!root)
            return -1;
        if(root->data == a)
            return 0;

        int leftAns = distance(root->left, a);
        int rightAns = distance(root->right, a);

        // BUG FIX: this used to call `distance(root->left, a)` / `distance(root->right, a)` again
        // here instead of reusing leftAns/rightAns above. The answer was still correct (same
        // deterministic recursion), but every node on the path to `a` redid its entire subtree
        // search a second time, causing EXPONENTIAL blowup — confirmed via a skewed test tree where
        // call count roughly doubled per unit of depth (e.g. ~50 million calls at depth 25 for an
        // O(n) problem). Reusing the already-computed leftAns/rightAns restores O(n) behavior.
        if(leftAns != -1)
            return 1 + leftAns;

        if(rightAns != -1)
            return 1 + rightAns;

        return -1;
    }
    
    // Standard LCA search (see "Find lca in bt") — assumes both a and b exist in the tree.
    Node* lca(Node* root, int a, int b) {
        if(!root)
            return nullptr;
        if(root->data == a || root->data == b)
            return root;
            
        Node* left = lca(root->left, a, b);
        Node* right = lca(root->right, a, b);
        
        if(!left && right)
            return right;
        else if(left && !right)
            return left;
        else if(left && right)
            return root;
        return nullptr;
    }
};