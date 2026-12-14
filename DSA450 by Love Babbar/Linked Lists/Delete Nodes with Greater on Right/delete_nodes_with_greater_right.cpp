#include <bits/stdc++.h>
using namespace std;

/*
Structure of a Linked List node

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

    Node* reverseList(Node* head) {
        Node* prev = nullptr;
        Node* curr = head;

        while(curr != nullptr) {
            Node* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        return prev;
    }

    // Keep a node iff nothing to its RIGHT (in the original list) is strictly greater than it.
    // Reversing the list turns "everything to the right" into "everything already visited" — so a
    // single left-to-right scan over the reversed list, tracking the running maximum seen so far,
    // can decide each node's fate in one pass: anything smaller than that running max had something
    // bigger come before it (i.e. to its right in the ORIGINAL order), so it gets deleted.
    Node* compute(Node* head) {

        // Reverse the list
        head = reverseList(head);

        // Maximum value seen so far
        int maxVal = head->data;

        Node* curr = head;

        while(curr != nullptr && curr->next != nullptr) {

            if(curr->next->data < maxVal) {
                // this node has a strictly greater element earlier in the reversed scan (i.e. to
                // its right in the original list) — delete it
                Node* temp = curr->next;
                curr->next = temp->next;
                delete temp;
            }
            else {
                // this node is >= everything seen so far — it survives, and becomes the new
                // running maximum for whatever comes next in the scan
                curr = curr->next;
                maxVal = curr->data;
            }
        }

        // Reverse back to original order
        head = reverseList(head);

        return head;
    }
};