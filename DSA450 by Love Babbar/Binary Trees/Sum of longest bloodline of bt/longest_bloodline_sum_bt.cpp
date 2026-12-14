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
    int sumOfLongRootToLeafPath(Node *root) {
        int sum = 0, len = 0, maxSum = 0, maxLen = 0;
        solve(sum, len, maxSum, maxLen, root);
        return maxSum;
    }
    
    void solve(int sum, int len, int &maxSum, int &maxLen, Node* root) {
        //one path complete
        if(!root) {
            //longer path
            if(len > maxLen) {
                maxLen = len;
                maxSum = sum;
            }
            //same path length found
            else if(len == maxLen) {
                maxSum = max(sum, maxSum);
            }
            
            //return!
            return;
        }
        
        //first add the current node's value to the sum and increment the length
        sum += root->data;
        solve(sum, len + 1, maxSum, maxLen, root->left);
        solve(sum, len + 1, maxSum, maxLen, root->right);
    }
};