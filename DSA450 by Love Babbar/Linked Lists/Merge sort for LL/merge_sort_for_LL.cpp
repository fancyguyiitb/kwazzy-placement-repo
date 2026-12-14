#include <bits/stdc++.h>
using namespace std;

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
    // Divide and conquer, same shape as merge sort for arrays: split in half via slow/fast pointers
    // (no random access in a linked list, so this is how "the middle" is found), recursively sort
    // each half, then merge the two now-sorted halves back together.
    Node* mergeSort(Node* head) {
        //singular list and empty lists are sorted
        if(!head || !head->next)
            return head;

        Node* middle = findMiddle(head);
        Node* head1 = head, *head2 = middle->next;
        middle->next = nullptr; // physically split the list into two independent halves

        Node* leftHalf = mergeSort(head1);
        Node* rightHalf = mergeSort(head2);

        return merge(leftHalf, rightHalf);
    }
    //middle should be similar to the way we find in arrays
    // slow lands on the LAST node of the first half (not the true middle for even lengths) —
    // this gives a stable split where the first half gets the extra node on odd-length inputs
    Node* findMiddle(Node* head) {
        Node* slow = head, *fast = head;
        while(slow && fast && fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        return slow;
    }

    // standard merge of two already-sorted lists; `<=` (not `<`) on ties keeps the merge STABLE,
    // always preferring p1 when values are equal
    Node* merge(Node* head1, Node* head2) {
        //if either list empty, return other one
        if(!head1)
            return head2;
        if(!head2)
            return head1;
            
        Node* p1 = head1, *p2 = head2;
        Node* dummy = new Node(-1);
        Node* tail = dummy;
        while(p1 && p2) {
            if(p1->data <= p2->data) {
                tail->next = p1;
                p1 = p1->next;
            }
            else {
                tail->next = p2;
                p2 = p2->next;
            }
            tail = tail->next;
        }
        
        tail->next = p1 ? p1 : p2;
        
        return dummy->next;
    }
};