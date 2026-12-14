/* Structure of Linked List Node
class Node {
 public:
    int data ;
    Node *next ;

    Node(int x) {
        data = x ;
        next = nullptr ;
    }
}; 
*/

class Solution {
  public:
    // Recursive: reverse everything AFTER head first (returning the reversed tail's new head,
    // which becomes the overall new head), then fix up the link between head and what used to be
    // its neighbor — head->next (now already reversed internally) needs to point BACK to head, and
    // head itself must become the new tail (next = nullptr).
    Node* reverseList(Node* head) {
        if(!head || !head->next) // 0 or 1 nodes are trivially already "reversed"
            return head;

        Node* revHead = reverseList(head->next);
        Node* front = head->next;
        front->next = head; // flip the link
        head->next = nullptr; // head is now the tail, so it points to nothing

        return revHead;
    }

    // Iterative: walk forward, flipping each node's `next` to point at the PREVIOUS node instead
    // of the next one — `next` is saved before overwriting curr->next, since it's needed to
    // continue the walk after the pointer is flipped.
    Node* reverseListIterative(Node* head) {
        Node* prev = nullptr;
        Node* curr = head;
        Node* next = nullptr;

        while(curr) {
            next = curr->next; // save before overwriting
            curr->next = prev; // flip the link
            prev = curr;
            curr = next;
        }

        return prev; // prev ends up at the old tail, now the new head
    }
};