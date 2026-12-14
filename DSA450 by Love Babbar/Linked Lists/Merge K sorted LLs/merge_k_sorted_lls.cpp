#include <bits/stdc++.h>
using namespace std;

/* Linked List Node Structure
class Node {
  public:
    int data;
    Node* next;
    Node(int x){
        data = x;
        next = nullptr;
    }
};
*/
// std::priority_queue is a MAX-heap by default (using std::less). Returning `a->data > b->data`
// here inverts that ordering, making the queue behave as a MIN-heap — exactly what's needed to
// always pop the smallest head node across all k lists next.
class Compare{
    public:
        bool operator()(Node* a, Node* b) {
            return a->data > b->data;
        }
};
class Solution {
  public:
    // k-way merge via min-heap: at any point, the smallest not-yet-emitted node across ALL k lists
    // must be the current head of one of them (each list is individually sorted) — so keeping just
    // the k current heads in the heap is enough; popping the global min and pushing its successor
    // maintains that invariant one step at a time.
    Node* mergeKLists(vector<Node*>& arr) {
        //cretae min heap to store LL nodes
        priority_queue<Node*, vector<Node*>, Compare> pq;
        for(auto list : arr)
            if(list) // skip empty lists; only non-null heads can be compared/ordered
                pq.push(list);

        Node* dummy = new Node(-1); // dummy head avoids special-casing the first node attached
        Node* tail = dummy;

        while(!pq.empty()) {
            Node* top = pq.top();
            pq.pop();

            tail->next = top; // append the current global-minimum node to the merged result
            tail = tail->next;

            if(top->next) // that list still has more nodes; re-enter its new head into the heap
                pq.push(top->next);
        }

        return dummy->next;
    }
};