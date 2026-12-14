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
//everything reamins the same, the push coindition from the else block is moved to the if block, so that the node is visited before going left, and not after coming back from left
class Solution {
    public:
        void flatten(Node* root) {
            Node* curr = root;
            vector<int> preorder;

            while(curr) {
                if(!curr->left) {
                    // no left subtree left to process -> visit this node, move right
                    preorder.push_back(curr->data);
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
                        preorder.push_back(curr->data); // visit curr before going left (preorder)
                        curr = curr->left;
                    }

                    else {
                        // thread already exists -> we've finished curr's left subtree and have
                        // returned to curr via the thread: remove the thread (restore the tree),
                        // then move right (curr was already visited before going left)
                        prev->right = nullptr;
                        curr = curr->right;
                    }
                }
            }

            return ans;
        }
};