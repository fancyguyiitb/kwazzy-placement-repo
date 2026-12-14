/* Structure of linked list Node
class Node {
  public:
    int data;
    Node* next;

    Node(int x){
        data = x;
        next = nullptr;
    }
};*/

class Solution {
  public:
    Node *reverseKGroup(Node *head, int k) {
        if(!head || k == 1)
            return head;
            
        Node* curr = head, *prev = nullptr;
        
        //reverse upto k nodes
        int count = 0;
        
        while(curr && count < k) {
            Node* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
            ++count;
        }
        
        //head is now at the tail of the reversed group: add further list to this
        head->next = reverseKGroup(curr, k);
        
        //since prev is now the head of our reversed k group
        return prev;
    }
};