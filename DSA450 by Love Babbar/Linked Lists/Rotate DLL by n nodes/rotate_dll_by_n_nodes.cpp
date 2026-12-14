class Solution {
public:
    Node* rotateDLL(Node* head, int k) {

        if(head == nullptr || head->next == nullptr || k == 0)
            return head;

        // Find tail and length
        Node* tail = head;
        int n = 1;

        while(tail->next != nullptr) {
            tail = tail->next;
            n++;
        }

        k %= n;

        if(k == 0)
            return head;

        // Make DLL circular
        tail->next = head;
        head->prev = tail;

        // New head is the k-th node from old head: rotating LEFT by k moves the first k nodes to
        // the end, so whatever was originally at position k (0-indexed) becomes the new head.
        // BUG FIX: this previously advanced `n - k` steps instead of `k` steps, landing on the
        // wrong node — e.g. for the classic example 1<->2<->3<->4<->5, k=2 (expected result
        // 3<->4<->5<->1<->2, so newHead should be node 3), advancing n-k=3 steps from head lands on
        // node 4, not node 3.
        Node* newHead = head;

        for(int i = 0; i < k; i++) {
            newHead = newHead->next;
        }

        // New tail is node immediately before new head
        Node* newTail = newHead->prev;

        // Break circular links
        newTail->next = nullptr;
        newHead->prev = nullptr;

        return newHead;
    }
};