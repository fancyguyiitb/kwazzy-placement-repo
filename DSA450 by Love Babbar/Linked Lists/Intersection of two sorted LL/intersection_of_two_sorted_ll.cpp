#include <bits/stdc++.h>
using namespace std;

/* Structure of a Linked list Node
class Node {
  public:
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
}; */

class Solution {
  public:
    // Merge-style two-pointer sweep over both SORTED lists: whichever pointer is behind (points at
    // the smaller value) can never match anything at the other pointer's current position or
    // earlier, so it's always safe to advance it. A NEW node is created for each match, rather than
    // re-linking existing nodes from either input list, so neither original list is mutated.
    Node* findIntersection(Node* head1, Node* head2) {
        Node* dummy = new Node(-1);
        Node* tail = dummy;

        Node* p1 = head1, *p2 = head2;

        while(p1 && p2) {
            if(p1->data == p2->data) {
                tail->next = new Node(p1->data);
                tail = tail->next;
                p1 = p1->next;
                p2 = p2->next;
            } else if(p1->data < p2->data) {
                p1 = p1->next; // p1's value too small to match anything at/after p2
            } else {
                p2 = p2->next; // p2's value too small to match anything at/after p1
            }
        }

        return dummy->next;
    }
};