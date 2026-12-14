#include <bits/stdc++.h>
using namespace std;

/*
class Node {
  public:
    int data;
    Node* next;
    Node(int x) {
        data = x;
        next = nullptr;
    }
};
*/

class Solution {
  public:
    Node *reverse(Node* head) {
        if(!head || !head->next)
            return head;
            
        Node* revHead = reverse(head->next);
        Node* front = head->next;
        front->next = head;
        head->next = nullptr;
        
        return revHead;
    }
    
    Node* removeLeadingZeros(Node* head) {
        //no leading zeros base case, but ignore where 0 itself is the answer
        // the `head->next` check is what preserves a lone 0 node: once only one node remains, the
        // loop stops even if that node's value is 0, instead of stripping the list down to nothing
        while(head && head->next && head->data == 0)
            head = head->next;

        return head;
    }

    // Lists are given most-significant-digit first — addition naturally works from the LEAST
    // significant digit instead, so reverse both inputs first to process them in that order.
    Node* addTwoLists(Node* head1, Node* head2) {
        //reverse the lists
        head1 = reverse(head1);
        head2 = reverse(head2);
        
        Node* p1 = head1, *p2 = head2;
        int carry = 0;
        Node* dummy = new Node(-1);
        Node* tail = dummy;
        
       while(p1 || p2 || carry) {
            int sum = carry;
            if(p1) {
                sum += p1->data;
                p1 = p1->next;
            }
            if(p2) {
                sum += p2->data;
                p2 = p2->next;
            }
            
            int res = sum % 10;
            carry = sum / 10;

            tail->next = new Node(res);
            tail = tail->next;
        }

        //reverse the list before returning
        // digits were appended least-significant-first (since that's the order they were computed
        // in), so the result built so far reads backwards — reverse it once more to restore the
        // normal most-significant-digit-first representation
        Node* result = reverse(dummy->next);
        
        result = removeLeadingZeros(result);
        
        return result;
    }
};