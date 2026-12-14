#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class Solution {
  public:
    // Standard BFS: a queue naturally processes nodes in the order they were discovered, which is
    // exactly level-by-level, left-to-right order (each node's children are enqueued right after
    // it, so they're processed only after every node already in the queue at that level).
    vector<int> levelOrder(Node* root) {
        vector<int> ans;
        if(!root)
            return ans;

        queue<Node*> q;
        q.push(root);

        while(!q.empty()) {
            Node* node = q.front();
            q.pop();
            ans.push_back(node->data);

            if(node->left)
                q.push(node->left);
            if(node->right)
                q.push(node->right);
        }

        return ans;
    }
};