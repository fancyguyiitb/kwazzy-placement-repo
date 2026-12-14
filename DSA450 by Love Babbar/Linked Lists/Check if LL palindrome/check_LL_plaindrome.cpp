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

/*
class Node {
  public:
    int data;
    Node *next;

    Node(int x) {
       data = x;
       next = nullptr;
    }
};*/

class Solution {
  public:
    bool isPalindrome(Node *head) {
        //  brute: compare this with reverse of it
        //optimal: reverse part after the mid, and then use 2 pointers

        // guard against an empty list: without this, `fast->next` below would dereference a null
        // `fast` and crash (an empty sequence is trivially a palindrome anyway)
        if(!head)
            return true;

        //find mid, but previous one
        // (loop stops with `slow` at the node BEFORE the true middle — this is what makes
        // `slow->next` the correct start of "the second half" to reverse and compare, for both
        // even- and odd-length lists: for odd length, the true middle node itself ends up excluded
        // from both halves, which is exactly right since a palindrome's middle element never needs
        // a pairing partner)
        Node* slow = head, *fast = head;

        while(fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        Node* revHead = reverse(slow->next);

        Node* p1 = head, *p2 = revHead;

        // only monitor the pointer on the second (reversed) list: it's always the shorter or equal
        // half, so stopping when p2 runs out is exactly enough comparisons, and p1 never needs to
        // advance past where p2 stops
        while(p2) {
            if(p1->data != p2->data) 
                return false;
                
            p1 = p1->next;
            p2 = p2->next;
        }
        
        return true;
    }
    
    Node* reverse(Node* head) {
        if(!head || !head->next) return head;

        Node* revHead = reverse(head->next);
        Node* front = head->next;
        front->next = head;
        head->next = nullptr;

        return revHead;
    }
};