#include <bits/stdc++.h>
using namespace std;

/* Structure of Linked List Node
class Node {
    int data;
    Node *next;

    Node(int x) {
        data = x;
        next = NULL;
    }
};
*/
class Solution {
public:
    Node* deleteNode(Node* head, int key) {
        // If the list is empty
        if(!head)
            return nullptr;

        //find node and its previous node
        Node* prev = head;
        Node* curr = head->next;

        while(curr != head && curr->data != key) {
            prev = curr;
            curr = curr->next;
        }

        //if head itself is to be deleted
        if(head->data == key) {
            //if single node is present
            if(head->next == head) {
                delete head;
                return nullptr;
            }

            //find last node
            Node* last = head;
            while(last->next != head) {
                last = last->next;
            }

            // BUG FIX: must remember and delete the ORIGINAL head node specifically — not `curr`.
            // `curr` comes from the unrelated search loop above, which was looking for the first
            // node matching `key` starting from head->next; if the list contains a DUPLICATE value
            // elsewhere (e.g. head=1, and some other node later in the list also has data=1), that
            // loop stops early at the duplicate instead of wrapping back to head, so `curr` ends up
            // pointing at the wrong node. Deleting that wrong node (without unlinking it from its
            // neighbors first) leaves a dangling pointer in the list, while the real head node is
            // never freed. Confirmed via testing: a circular list A(1)->B(2)->C(1)->A, deleting
            // key=1, segfaults with the old code (which does `delete curr`).
            Node* oldHead = head;

            head = head->next;
            last->next = head;

            delete oldHead;
            return head;
        }

        //if node to be deleted is not found
        if(curr == head) {
            return head;
        }

        //deleting any other node
        prev->next = curr->next;
        delete curr;

        return head;
    }
};