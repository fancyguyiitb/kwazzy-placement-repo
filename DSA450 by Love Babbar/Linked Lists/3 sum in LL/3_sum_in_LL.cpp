#include <bits/stdc++.h>
using namespace std;

/* Node is defined as
class Node {
  public:
    int data;
    Node* next, *prev;
    Node(int x){
        data = x;
        next = nullptr;
    }
};
*/

// function to count pairs whose sum equal to given 'value', searching within the doubly linked
// list range [first, last] (inclusive)
//
// This function previously had several compile-blocking bugs:
//   1. It was named `countTriplets`, identical to the OTHER countTriplets below — a redefinition
//      error, since `Node*` and `struct Node*` are the same type in C++ (the `struct` keyword here
//      is just an elaborated-type-specifier, not a distinct overload).
//   2. Its signature was `(Node* head, int value)` — 2 parameters — but it's called below as
//      `countPairs(first, last, x - current->data)`, 3 arguments, with a different name entirely.
//   3. The body referenced `first` and `second` pointers that were never declared anywhere in this
//      function.
// Fixed by renaming it to `countPairs` and giving it the (first, last, value) signature the call
// site actually expects, with `second` initialized from the `last` parameter.
int countPairs(Node* first, Node* last, int value) {
    int count = 0;
    Node* second = last;

    // The loop terminates when either of two pointers
    // become NULL, or they cross each other (second->next
    // == first), or they become same (first == second)
    while (first != NULL && second != NULL &&
           first != second && second->next != first) {

        // pair found
        if ((first->data + second->data) == value) {

            // increment count
            count++;

            // move first in forward direction
            first = first->next;

            // move second in backward direction
            second = second->prev;
        }

        // if sum is greater than 'value'
        // move second in backward direction
        else if ((first->data + second->data) > value)
            second = second->prev;

        // else move first in forward direction
        else
            first = first->next;
    }

    // required count of pairs
    return count;
}

// function to count triplets in a sorted doubly linked list
// whose sum is equal to a given value 'x'
int countTriplets(struct Node* head, int x)
{
    // if list is empty
    if (head == NULL)
        return 0;

    struct Node* current, *first, *last;
    int count = 0;

    // get pointer to the last node of
    // the doubly linked list
    last = head;
    while (last->next != NULL)
        last = last->next;

    // traversing the doubly linked list
    for (current = head; current != NULL; current = current->next) {

        // for each current node
        first = current->next;

        // count pairs with sum(x - current->data) in the range
        // first to last and add it to the 'count' of triplets
        count += countPairs(first, last, x - current->data);
    }

    // required count of triplets
    return count;
}
