#include <bits/stdc++.h>
using namespace std;

/* Structure of Binary Tree Node
class Node {
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};*/

class Solution {
  public:
    // Level-order BFS, same mechanism as "Level order traversal", but each level's values are
    // collected into a temporary buffer first and only appended to `ans` AFTER deciding whether
    // this level reads left-to-right or right-to-left (alternating every level).
    vector<int> zigZagTraversal(Node* root) {
        vector<int> ans;

        // BUG FIX: original code unconditionally did `q.push(root)` with no null check, so an
        // empty tree pushed a nullptr into the queue; the loop then did `frontNode->data` on that
        // nullptr and crashed. Confirmed via a compiled test: zigZagTraversal(nullptr) segfaulted
        // (same bug as in "Level order reverse" — guarding against it here matches that fix).
        if(!root)
            return ans;

        queue<Node*> q;
        q.push(root);
        bool leftToRight = true;

        while(!q.empty()) {
            int size = q.size();
            vector<int> temp;
            for(int i=0; i < size; i++) {
                Node* frontNode = q.front();
                q.pop();

                temp.push_back(frontNode->data);

                if(frontNode->left)
                    q.push(frontNode->left);
                if(frontNode->right)
                    q.push(frontNode->right);
            }

            if(leftToRight) {
                for(auto it : temp)
                    ans.push_back(it);
            } else {
                for(int i = temp.size() - 1; i >= 0; i--)
                    ans.push_back(temp[i]);
            }
            leftToRight = !leftToRight;
        }
        return ans;
    }
};