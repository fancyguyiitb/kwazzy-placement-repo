#include <bits/stdc++.h>
using namespace std;

/* The structure of linked list Node
struct Node
{
  int data;
  struct Node *next;

  Node(int x){
      data = x;
      next = nullptr;
  }
};
*/

class Solution {
  public:
    // NOTE: for a single-node circular list (head->next == head), the loop below never executes
    // (fast->next is already head), so slow stays at head and head2 ends up equal to head itself —
    // both halves returned are the same single node. "Splitting" a 1-node list into two halves
    // isn't really well-defined, so this degenerate case isn't specially handled here.
    pair<Node *, Node *> splitList(struct Node *head) {
        // Find the midpoint using slow/fast pointers. The two loop-stop conditions handle both
        // parities: `fast->next != head` catches the even-length case (fast reaches the node just
        // before wrapping), and `fast->next->next != head` catches the odd-length case (fast's
        // 2-step jump would land exactly on head) — together they stop slow at the last node of
        // what will become the first half, which gets the extra node when the list length is odd.
        Node *slow = head, *fast = head;
        while(slow && fast && fast->next != head && fast->next->next != head) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // head2 is the first node of the second half; close the first half into its own circle
        Node* head2 = slow->next;
        slow->next = head;

        // walk to the end of the second half (the node whose next still points at the original
        // head) and close it into its own circle too
        Node* temp = head2;
        while(temp->next != head) {
            temp = temp->next;
        }
        temp->next = head2;

        return {head, head2};
    }
};