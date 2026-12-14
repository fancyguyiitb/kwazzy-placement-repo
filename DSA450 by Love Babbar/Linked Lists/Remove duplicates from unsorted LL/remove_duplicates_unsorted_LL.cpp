/* Structure of linked list Node
class Node {
public:
    int data;
    Node *next;
    Node(int x) {
        data = x;
        next = nullptr;
    }
};*/
class Solution {
  public:
    // Since the list is NOT sorted, a duplicate of curr's value could be anywhere earlier in the
    // list, not necessarily adjacent — so unlike the sorted-list version, a hash set is needed to
    // remember every value seen so far. Only the FIRST occurrence of each value survives; every
    // later occurrence gets deleted.
    Node* removeDuplicates(Node* head) {
        // brute: nested loops
        // better: sort the array and redo prev ques
        // optimal: use hashing
        if(!head || !head->next)
            return head;
        unordered_map<int, bool> mp;

        Node* curr = head, *prev = nullptr;

        while(curr) {
            if(mp[curr->data]) {
                // already seen this value before — delete curr, prev stays where it is (it's
                // already pointing at the last surviving node)
                Node* toDel = curr;
                prev->next = toDel->next;
                toDel->next = nullptr;
                delete(toDel);
                curr = prev->next;
            }
            else {
                // first time seeing this value — keep it, record it, and advance both pointers
                mp[curr->data] = true;
                prev = curr;
                curr = curr->next;
            }
        }

        return head;
    }
};