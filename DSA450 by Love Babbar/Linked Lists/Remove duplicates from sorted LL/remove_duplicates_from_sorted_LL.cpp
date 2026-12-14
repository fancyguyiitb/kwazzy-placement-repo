/* Structure of linked list Node
class Node {
  public:
    int data;
    Node *next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
};
*/
class Solution {
  public:
    // Since the list is SORTED, every duplicate of curr's value is guaranteed to sit immediately
    // next to it — no need to look further ahead or track what's been seen (unlike the unsorted
    // version, which needs a hash set for exactly that reason).
    Node* removeDuplicates(Node* head) {
        Node* curr = head;

        while(curr) {
            if(curr->next && curr->data == curr->next->data) {
                Node* toDelete = curr->next;
                curr->next = toDelete->next;
                toDelete->next = nullptr;
                delete(toDelete);
            }
            //current node might also be duplicate, so only move curr ahead after dealing with all duplicates
            else
                curr = curr->next;
        }

        return head;
    }
};