#include <bits/stdc++.h>
using namespace std;

/* Definition for Node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/

class Solution
{
public:
    bool isIsomorphic(Node *root1, Node *root2)
    {
        // base cases:
        if (!root1 && !root2)
            return true; // both are nullptr, so they are isomorphic

        if (!root1 || !root2)
            return false; // one is nullptr and the other is not, so they are not isomorphic

        if (root1->data != root2->data)
            return false; // data doesn't match, so they are not isomorphic

        return (isIsomorphic(root1->left, root2->left) && isIsomorphic(root1->right, root2->right) || isIsomorphic(root1->left, root2->right) && isIsomorphic(root1->right, root2->left)); // check both possibilities: without flip and with flip
    }
};