#include <bits/stdc++.h>
using namespace std;

/* Structure of binary tree node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};*/

class Solution {
  public:
    // A "diagonal" is the set of nodes reachable from some starting node by following only RIGHT
    // pointers — so every node in a diagonal shares the same "diagonal distance" (conceptually:
    // going left moves to the NEXT diagonal, going right stays on the SAME diagonal). The queue
    // holds one representative per not-yet-processed diagonal: popping one and walking its entire
    // right-chain collects that whole diagonal in order, while any left children encountered along
    // the way are queued as the starting points of later (deeper) diagonals.
    vector<int> diagonal(Node *root) {
        vector<int> ans;
        if(!root)
            return ans;

        queue<Node*> q;
        q.push(root);

        while(!q.empty()) {
            Node* temp = q.front();
            q.pop();

            // walk this entire diagonal via right pointers, queuing any left children as the
            // start of a new diagonal to process later
            while(temp) {
                ans.push_back(temp->data);

                if(temp->left)
                    q.push(temp->left);

                temp = temp->right;
            }
        }

        return ans;
    }
};