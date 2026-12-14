#include <bits/stdc++.h>
class Solution {
public:
    Node* reverseDLLIterative(Node* head) {
        Node* current = head;
        Node* prev = nullptr;
        Node* next = nullptr;

        while (current != nullptr) {
            next = current->next;
            current->next = prev;
            current->prev = next;
            prev = current;
            current = next;
        }

        return prev;
    }

    Node* reverseDLLRecursive(Node* head) {
        if (head == nullptr || head->next == nullptr) { //empty list or single node
            return head;
        }

        swap(head->next, head->prev);

        if (head->prev == nullptr) { //if we have reached the new head
            return head;
        }

        return reverseDLLRecursive(head->prev); //move to the next node in the original list
    }
};