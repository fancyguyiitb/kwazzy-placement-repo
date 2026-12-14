#include <bits/stdc++.h>
using namespace std;

/* Structure of a Node of the Doubly Linked List
class Node {
public:
    int data;
    Node *next;
    Node *prev;
    Node(int val)
    {
        data = val;
        this->next = nullptr;
        this->prev = nullptr;
    }
};
*/

class Solution {
  public:
    class Compare {
        public:
            bool operator()(Node* a, Node* b) {
                return a->data > b->data;
            }
    };
    Node* sortKSortedDLL(Node* head, int k) {
        if(!head)
            return nullptr;
            
        //cretae a min heap of k+1 size
        priority_queue<Node*, vector<Node*>, Compare> pq;
        
        //push first k + 1 elements into the min heap
        Node* curr = head;
        for(int i=0; i <= k; i++) {
            if(curr) {
                pq.push(curr);
                curr = curr->next;
            }
        }
        
        Node* newHead = nullptr, *last = nullptr;
        
        while(!pq.empty()) {
            Node* smallest = pq.top();
            pq.pop();
            
            //if this is the first node, we must initialise head with it
            if(!newHead) {
                newHead = smallest;
                newHead->next = nullptr;
                // BUG FIX: must also reset prev to nullptr — `smallest` is some node plucked from
                // the middle of the original list, so its `prev` still points at whatever preceded
                // it there. Left unset, this becomes a genuinely incorrect (and in general cyclic)
                // backward link once the list is rebuilt. Confirmed via testing: for a 1-sorted DLL
                // 2<->1<->4<->3, sorting it left the new head's `prev` pointing at a later node in
                // the new list, so walking `prev` from the tail looped forever instead of reaching
                // nullptr.
                newHead->prev = nullptr;
                last = newHead;
            }
            
            //else, append to the new list
            else {
                last->next = smallest;
                smallest->prev = last;
                last = smallest;
            }
            
            //push the next element into the PQ
            if(curr) {
                pq.push(curr);
                curr = curr->next;
            }
        }
        //point last node to null
        last->next = nullptr;
        
        return newHead;
        
    }
};
