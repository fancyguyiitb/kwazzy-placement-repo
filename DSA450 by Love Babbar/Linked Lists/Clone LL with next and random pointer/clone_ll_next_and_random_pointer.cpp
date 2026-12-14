#include <bits/stdc++.h>
using namespace std;

/* Structure of Linked List Node
class Node {
  public:
    int data;
    Node* next;
    Node* random;

    Node(int x) {
        data = x;
        next = random = nullptr;
    }
};*/

class Solution {
  public:
    // O(1) extra space (beyond the clone nodes themselves) via interleaving — avoids the brute-force
    // hashmap approach (original node -> clone node) by instead placing each clone directly after
    // its original, which lets `original->random->next` serve as a free lookup for "the clone of
    // original's random target" in phase 2, with no hashmap needed.
    Node* cloneLinkedList(Node* head) {
        // brute: copy whole list using hashmap
        //optimal: insert nodes in between LL itself

        // Phase 1: interleave a clone after each original node: A->B->C becomes A->A'->B->B'->C->C'
        Node* temp = head;
        while(temp) {
            Node* copyNode = new Node(temp->data);
            Node* nextNode = temp->next;
            temp->next = copyNode;
            copyNode->next = nextNode;
            temp = nextNode;
        }

        //now connect the random pointers
        // for each original, its clone's random should point at the CLONE of its own random target.
        // Since clones are interleaved right after their originals, "clone of X" is just X->next —
        // so original->random->next gives exactly that, without any hashmap lookup.
        temp = head;

        while(temp) {
            //do note that temp's random can be null!
            if(temp->random)
                temp->next->random = temp->random->next;
            temp = temp->next->next;
        }

        //create the final list
        // Un-interleave: pull each clone out into its own list (tail), while simultaneously
        // restoring each original's `next` back to the next ORIGINAL node (undoing phase 1's splice)
        temp = head;
        Node* dummy = new Node(-1);
        Node* tail = dummy;


        while(temp) {
            tail->next = temp->next; // attach the clone to the result list
            temp->next = temp->next->next; // restore original's next, skipping past its clone
            tail = tail->next;
            temp = temp->next; // temp->next was just updated above to the next ORIGINAL node
        }

        return dummy->next;
    }
};