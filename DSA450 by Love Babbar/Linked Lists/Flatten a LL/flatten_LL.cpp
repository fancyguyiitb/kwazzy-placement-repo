#include <bits/stdc++.h>
using namespace std;

/* Structure of Linked List Node
class Node {
public:
    int data;
    Node* next;
    Node* bottom;

    Node(int x) {
        data = x;
        next = nullptr;
        bottom = nullptr;
    }
};*/

class Solution {
  public:
    // Recursive, merge-sort-style flatten: each column (reached via `next`) is already individually
    // sorted along its own `bottom` chain. Recursively flatten everything from the SECOND column
    // onward into one single sorted `bottom`-chain, then merge that with the first column's own
    // chain — same divide-and-conquer shape as merge sort, just merging on `bottom` instead of
    // comparing/recursing on array halves.
    Node* flatten(Node* head) {
        if(!head || head->next == nullptr)
            return head;

        Node* head1 = head;
        Node* nextHead = head->next;
        // Disconnect the next pointer to avoid cycles — this only severs the HORIZONTAL link out of
        // this column's head; head1's own `bottom` chain (its vertical sorted list) is untouched.
        head1->next = nullptr;
        Node* head2 = flatten(nextHead);

        return merge(head1, head2);
    }

    // function to merge two sorted linked lists, linked via `bottom` (not `next`) — the final
    // flattened structure is a single chain of `bottom` pointers
    Node* merge(Node* a, Node* b) {
        if(!a)
            return b;
        if(!b)
            return a;

        Node* dummy = new Node(0);
        Node* tail = dummy;
        Node* p1 = a;
        Node* p2 = b;

        while(p1 && p2) {
            if(p1->data < p2->data) {
                tail->bottom = p1;
                p1 = p1->bottom;
            } else {
                tail->bottom = p2;
                p2 = p2->bottom;
            }
            tail = tail->bottom;
        }

        // Append any remaining nodes from either list
        if(p1)
            tail->bottom = p1;
        if(p2)
            tail->bottom = p2;

        return dummy->bottom;
    }
};