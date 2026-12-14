#include <bits/stdc++.h>
using namespace std;

/* Node is defined as
  class Node {
  public:
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
};
*/
class Solution {
public:
    // Partition into 3 separate chains (one per value), then re-link them together. A subtle but
    // important property this relies on: while a chain is still empty, its "tail" pointer (zero/
    // one/two) still points at its own dummy node — so the very first append (`tail->next = curr`)
    // writes directly into `xDummy.next`, which is exactly what's needed to make that dummy node's
    // `.next` correctly become the chain's real head.
    Node* segregate(Node* head) {
        if (!head || !head->next)
            return head;

        Node zeroDummy(-1), oneDummy(-1), twoDummy(-1);
        Node *zero = &zeroDummy, *one = &oneDummy, *two = &twoDummy;

        for (Node* curr = head; curr; ) {
            Node* next = curr->next;

            if (curr->data == 0) {
                zero->next = curr;
                zero = curr;
            }
            else if (curr->data == 1) {
                one->next = curr;
                one = curr;
            }
            else {
                two->next = curr;
                two = curr;
            }

            curr = next;
        }

        two->next = nullptr; // terminate the 2-chain (it may still point at a stale old `next`)

        // Connect non-empty lists: we HAVE to connect 0 list with either 1, or 2, whichever exists.
        // (if the 1-chain is empty, skip straight to connecting 0 with 2, since linking to an empty
        // chain would just attach nothing)
        if(oneDummy.next) {
            zero->next = oneDummy.next; //connect 0 list with 1 list
            one->next = twoDummy.next; //connect 1 list with 2 list
        }
        else
            zero->next = twoDummy.next; //connect 0 list with 2 list if 1 list is empty

        //return whichever list is not empty — note zeroDummy.next may have just been overwritten
        //above (if there were no actual 0-nodes, `zero` was still &zeroDummy, so `zero->next = ...`
        //wrote straight into zeroDummy.next), which is exactly what correctly propagates the real
        //combined head forward when the 0-chain itself was empty
        if(zeroDummy.next)
            return zeroDummy.next;

        else if(oneDummy.next)
            return oneDummy.next;

        return twoDummy.next;
    }
};