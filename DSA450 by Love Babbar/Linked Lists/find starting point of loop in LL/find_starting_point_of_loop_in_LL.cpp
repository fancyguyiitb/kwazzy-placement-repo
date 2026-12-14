#include <bits/stdc++.h>
using namespace std;

/*
class Node {
public:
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
    int cycleStart(Node* head) {
        Node* meetingPoint = findCycle(head);
        if(!meetingPoint)
            return -1;

        // BUG FIX: findNode already returns the 1-indexed position of the cycle-start node (its
        // internal `cnt` starts at 1 for `head` itself) — adding another +1 here double-counts,
        // e.g. for a cycle starting at head it returned 2 instead of the correct 1. Confirmed via
        // testing: a cycle starting at the 3rd node returned 4 instead of 3 with the extra +1.
        return findNode(head, meetingPoint);
    }
    
    // Floyd's cycle detection, phase 1: slow (1 step) and fast (2 steps) are guaranteed to meet
    // SOMEWHERE inside the cycle if one exists — not necessarily at its start.
    Node* findCycle(Node* head) {
        Node* slow = head, *fast = head;
        while(slow && fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if(slow == fast)
                return slow;
        }
        return nullptr;
    }

    // Floyd's cycle detection, phase 2: a classic (if initially non-obvious) property of the
    // algorithm is that moving one pointer from `head` and another from the phase-1 meeting point,
    // both one step at a time, makes them converge EXACTLY at the cycle's starting node.
    int findNode(Node* head, Node* meetingPoint) {
        Node* ptr1 = head, *ptr2 = meetingPoint;
        while(ptr1 != ptr2) {
            ptr1 = ptr1->next;
            ptr2 = ptr2->next;
        }

        // ptr1 (== ptr2) now sits at the cycle's start; count its 1-indexed position from head
        Node* temp = head;
        int cnt = 1;
        while(temp != ptr1) {
            ++cnt;
            temp = temp->next;
        }

        return cnt;
    }
};