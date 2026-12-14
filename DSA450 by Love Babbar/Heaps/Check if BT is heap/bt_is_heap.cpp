/*
class Node {
   public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};
*/

class Solution {
    public:
      bool isHeap(Node* tree) {
          return isCompleteBST(tree) && isHeapCheck(tree);
      }
      
      bool isCompleteBST(Node* root) {
          //all levels must be completely filled, if not last level, and at last level, nodes must be filled from left to right
          queue<Node*> q;
          q.push(root);
          bool nullFound = false;
          while(!q.empty()) {
              Node* curr = q.front(); q.pop();
              if(curr) {
                  if(nullFound)
                      return false;
                  q.push(curr->left);
                  q.push(curr->right);
              }
              else
                  nullFound = true;
          }
          return true;
      }
      
      bool isHeapCheck(Node* root) {
          if(!root)
              return true;
          
          if(root->left && root->left->data > root->data)
              return false;
          if(root->right && root->right->data > root->data)
              return false;
              
          return isHeapCheck(root->left) && isHeapCheck(root->right);
      }
  };