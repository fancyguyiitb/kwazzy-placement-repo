#include <bits/stdc++.h>
using namespace std;

/* The structure of linked list Node
struct Node
{
  int data;
  struct Node *next;

  Node(int x){
      data = x;
      next = nullptr;
  }
};
*/

class Solution {
  public:
    Node* intersectPoint(Node* head1, Node* head2) {
        Node* temp1 = head1;
        Node* temp2 = head2;
        //if intersection exists, return it, else return nullptr
        while(temp1 != temp2) {
            if(temp1)
                temp1 = temp1->next;
            else
                temp1 = head2;

            if(temp2 == nullptr) {
                temp2 = head1;
            } else {
                temp2 = temp2->next;
            }
        }

        return temp1;
    }
};