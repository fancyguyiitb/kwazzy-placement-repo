/* Structure of Linked List Node
class Node {
  public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};
*/
class Solution {
  public:
    void removeLoop(Node* head) {
        //find loop in the LL
        Node* meetPoint = detectCycle(head);
        //if no cycle, nothing to reove, return
        if(!meetPoint)
            return;

        Node* startingNode = findStartingNode(head, meetPoint);

        // walk forward from the cycle's start until finding the node whose `next` points BACK to
        // the start — that's the last node of the cycle. This correctly handles the edge case where
        // the whole list is one big cycle (startingNode == head): the walk just goes all the way
        // around once, landing on the list's actual last node.
        Node* ptr = startingNode;
        while(ptr->next != startingNode)
            ptr = ptr->next;

        // cut the cycle by making the last node point to nothing, instead of back to the start
        ptr->next = nullptr;
    }

    // Floyd's cycle detection, phase 1: slow/fast meet somewhere inside the cycle (not necessarily
    // at its start) if one exists.
    Node* detectCycle(Node* head) {
        Node* slow = head, *fast = head;

        while(slow && fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;

            if(slow == fast)
                return slow;
        }

        return nullptr;
    }

    // Floyd's cycle detection, phase 2: a pointer from head and a pointer from the phase-1 meeting
    // point, advanced one step at a time, converge exactly at the cycle's starting node.
    Node* findStartingNode(Node* head, Node* meetPoint) {
        Node* slow = head, *fast = meetPoint;

        while(slow !=  fast) {
            slow = slow->next;
            fast = fast->next;
        }

        return slow;
    }
};