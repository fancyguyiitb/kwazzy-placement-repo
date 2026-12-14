#include <bits/stdc++.h>
using namespace std;

/* Structure of Tree Node
class Node {
  public:
    int data;
    Node* left;
    Node* right; 
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    vector<int> reverseLevelOrder(Node *root) {
        // we do normal LOT but use a stack to store the elements, and process right subtree before left subtree
        vector<int> ans;

        // BUG FIX: original code unconditionally did `q.push(root)` with no null check, so an
        // empty tree pushed a nullptr into the queue; the loop then did `front->data` on that
        // nullptr and crashed. Confirmed via a compiled test: calling reverseLevelOrder(nullptr)
        // segfaulted. Guarding against it here matches every other traversal in this folder.
        if(!root)
            return ans;

        stack<int> st;
        queue<Node*> q;
        q.push(root);
        
        while(!q.empty()) {
            Node* front = q.front();
            q.pop();
            
            //push element into stack isntead of ans
            st.push(front->data);
            
            //process right subtree first
            if(front->right)
                q.push(front->right);
                
            if(front->left)
                q.push(front->left);
        }
        
        while(!st.empty()) {
            ans.push_back(st.top());
            st.pop();
        }
        
        return ans;
    }
};