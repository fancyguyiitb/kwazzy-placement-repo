# Convert a Binary (Search) Tree to a Sorted Doubly Linked List

## Problem

Given the root of a BST, convert it **in place** into a sorted doubly linked list — reusing each node's `left` pointer as the "previous" link and `right` as the "next" link — and return the head of the list.

Example:

```text
      4
     / \
    2   6
   / \ / \
  1  3 5  7
→ 1 <-> 2 <-> 3 <-> 4 <-> 5 <-> 6 <-> 7
```

Uses the same Morris-traversal threading technique as [Morris Traversal](../Morris%20Traversal/readme.md).

---

## Intuition

The sorted order is exactly the tree's **inorder traversal**. Rather than collecting values into a separate list and rebuilding a DLL from scratch (`O(n)` extra space), this does the conversion directly during a **Morris inorder traversal**: instead of just visiting each node, it links each node to the previously-visited node as it goes, repurposing `left`/`right` from "tree child pointers" into "DLL prev/next pointers" the moment they're no longer needed for tree structure.

---

## Approach

Maintain `curr` (Morris traversal cursor), `prev` (the last node converted so far), and `head` (the first node in inorder, i.e. the list's head). While `curr` isn't null:

1. **No left child:** this node is ready to be visited/linked.
   - If `head` is still unset, this is the very first node — set `head = curr`.
   - If there's a `prev` node, link them: `prev->right = curr` and `curr->left = prev`.
   - Advance: `prev = curr`, `curr = curr->right`.
2. **Has a left child:** find the inorder predecessor via Morris threading (same as the Morris Traversal problem).
   - **No thread yet:** create it (`pred->right = curr`), descend into `curr->left`.
   - **Thread exists** (second visit — left subtree fully processed): remove the thread, then do the same head/link/advance steps as case 1.
3. After the loop, `prev` is the last node — close off the list's tail: `prev->right = nullptr`.
4. Return `head`.

The key correctness point: `curr->left` only ever gets overwritten with the DLL "prev" pointer **after** that node's left subtree has already been completely traversed (and itself converted) — so the original tree-structure left pointer is never needed again by the time it gets repurposed.

---

## Code

```cpp
class Solution {
public:
    // Converts a BST in place into a sorted doubly linked list (reusing `left` as the "prev"
    // pointer and `right` as the "next" pointer), using Morris inorder traversal so no extra
    // O(h) stack/recursion space is needed. The tricky part: `curr->left` is overwritten with the
    // DLL back-pointer in BOTH places below, but only ever AFTER that node's left subtree has
    // already been fully traversed and converted — so the original tree-structure pointer is
    // never needed again once it gets repurposed as the DLL link.
    Node* treeToDLL(Node* root) {
        if(!root)
            return nullptr;

        Node* curr = root;
        Node* prev = nullptr;
        Node* head = nullptr;

        while(curr) {

            // No left subtree
            if(!curr->left) {

                // First node in inorder
                if(!head)
                    head = curr;

                // Connect previous node <-> current node
                if(prev) {
                    prev->right = curr;
                    curr->left = prev;
                }

                prev = curr;
                curr = curr->right;
            }

            // Left subtree exists
            else {
                Node* pred = curr->left;

                // Find inorder predecessor
                while(pred->right && pred->right != curr)
                    pred = pred->right;

                // Create Morris thread
                if(!pred->right) {
                    pred->right = curr;
                    curr = curr->left;
                }

                // Thread already exists -> second visit
                else {
                    pred->right = nullptr;

                    if(!head)
                        head = curr;

                    if(prev) {
                        prev->right = curr;
                        curr->left = prev;
                    }

                    prev = curr;
                    curr = curr->right;
                }
            }
        }

        // Last node should have no right pointer
        if(prev)
            prev->right = nullptr;

        return head;
    }
};
```

---

## Example

Consider a 3-node BST `2 -> left=1, right=3`:

```text
    2
   / \
  1   3
```

```text
curr=2: has left(1) -> pred=1, pred->right=null -> thread pred->right=2, curr=1

curr=1: no left -> head=1 (first node); prev=null so no link yet; prev=1, curr=curr->right=2 (follows thread!)

curr=2: has left(1) -> pred=1, pred->right=2==curr -> thread found
        -> remove thread: pred->right=null
        -> head already set; link prev(1)<->curr(2): 1->right=2, 2->left=1
        -> prev=2, curr=curr->right=3

curr=3: no left -> head already set; link prev(2)<->curr(3): 2->right=3, 3->left=2
        -> prev=3, curr=curr->right=null -> loop ends

prev(3)->right = null  (close the tail)
return head = node 1
```

Result: `1 <-> 2 <-> 3`, verified in both directions.

---

## Complexity

- **Time:** `O(n)` — each edge is traversed at most twice, same as Morris traversal.
- **Space:** `O(1)` extra space — no recursion stack, since this is a Morris-style traversal.

---

## Pattern to Remember

```text
treeToDLL(root):
  curr = root; prev = null; head = null
  while curr:
    if curr.left is null:
      if head is null: head = curr
      if prev: prev.right = curr; curr.left = prev   (link)
      prev = curr; curr = curr.right
    else:
      pred = rightmost node of curr.left subtree (or thread back to curr)
      if pred.right is null: pred.right = curr; curr = curr.left   (thread)
      else: pred.right = null; <same head/link/advance steps as above>
  if prev: prev.right = null   (close the tail)
  return head
```

### Key Idea

> **Any Morris-traversal-based "visit each node" algorithm can be upgraded to "visit AND relink each node" for free — the traversal already touches every node exactly at the moment its position in the final order is determined, which is exactly when it's safe to wire it into a DLL using pointers the tree no longer needs.**
