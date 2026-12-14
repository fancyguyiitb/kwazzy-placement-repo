/* Structure of DLL Node

class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int x) {
        data = x;
        next = nullptr;
        prev = nullptr;
    }
};
*/

class Solution {
public:
    Node* reverseKGroup(Node* head, int k) {

        if(!head || k == 1)
            return head;

        Node* curr = head;
        Node* prev = nullptr;
        int count = 0;

        // Reverse k nodes
        while(curr && count < k) {
            Node* next = curr->next;

            // Reverse both pointers
            curr->next = prev;
            curr->prev = next;

            prev = curr;
            curr = next;

            count++;
        }

        // head is now the tail of the reversed group
        head->next = reverseKGroup(curr, k);

        // Connect the next group's prev pointer
        if(head->next) {
            head->next->prev = head;
        }

        // prev is the new head of this group
        prev->prev = nullptr; // Set the prev of the new head to nullptr

        return prev;
    }
};