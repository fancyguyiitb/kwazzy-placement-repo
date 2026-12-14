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

class Solution {
    public:
        // Morris Inorder Traversal: visits every node in inorder WITHOUT recursion or an explicit
        // stack, by temporarily threading each node's inorder predecessor's right pointer back to
        // itself, then undoing the thread once it's been used — giving O(1) extra space instead of
        // the usual O(h) recursion/stack space.
        //
        // BUG FIX: this function was declared `void` but its body builds `ans` and does
        // `return ans;` — a return-type mismatch that fails to compile ("return-statement with a
        // value, in function returning 'void'", confirmed via g++). The traversal logic itself
        // was already correct; only the declared return type needed fixing to vector<int>.
        vector<int> flatten(Node* root) {
            Node* curr = root;
            vector<int> ans;

            while(curr) {
                if(!curr->left) {
                    // no left subtree left to process -> visit this node, move right
                    ans.push_back(curr->data);
                    curr = curr->right;
                }

                else {
                    // find curr's inorder predecessor: the rightmost node in curr's left subtree
                    Node* prev = curr->left;

                    while(prev->right && prev->right != curr)
                        prev = prev->right;

                    if(!prev->right) {
                        // no thread yet: create one pointing back to curr, then descend left
                        // (curr isn't visited yet — its left subtree must be processed first)
                        prev->right = curr;
                        curr = curr->left;
                    }

                    else {
                        // thread already exists -> we've finished curr's left subtree and have
                        // returned to curr via the thread: remove the thread (restore the tree),
                        // visit curr now, then move right
                        prev->right = nullptr;
                        ans.push_back(curr->data);
                        curr = curr->right;
                    }
                }
            }

            return ans;
        }
};