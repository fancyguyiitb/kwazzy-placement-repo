# Flatten a BST to a Sorted Singly Linked List

## Problem

Given the root of a BST, flatten it in place into a sorted **singly** linked list — reusing each node's `right` pointer as "next", with `left` set to `nullptr` on every node — and return the head.

Example:

```text
      4
     / \
    2   6
   / \
  1   3
→ 1 -> 2 -> 3 -> 4 -> 6
```

Cross-references [Convert BT to DLL](../../Binary%20Trees/Convert%20BT%20to%20DLL/readme.md) — the doubly-linked-list version of the same idea; this one only needs the `right`/"next" direction, so no `left`/"prev" linking is required.

---

## Intuition

Same Morris-threading technique as the BT-to-DLL conversion: use Morris inorder traversal (no recursion stack needed) and, instead of just *visiting* each node, link it onto the growing list the moment it's visited. Since only a singly linked list is needed here (no backward "prev" pointer), the solution is slightly simpler — each node's `left` is just cleared to `nullptr` rather than repurposed as a back-link. A **dummy head node** sidesteps the "is this the very first node?" special case that the doubly-linked version needs: `prev` always starts pointing somewhere valid (`dummy`), so the very first real node is linked in exactly the same way as every subsequent one.

---

## Approach

Maintain `curr` (Morris cursor), `prev` (last node appended to the list so far, starting at `dummy`). While `curr` isn't null:

1. **No left child:** ready to append. `prev->right = curr`, clear `curr->left = nullptr`, advance `prev = curr`, then `curr = curr->right`.
2. **Has a left child:** find the inorder predecessor via Morris threading.
   - **No thread yet:** create it (`pred->right = curr`), descend into `curr->left`.
   - **Thread exists** (returning after the left subtree is done): remove it, then do the same append steps as case 1.
3. After the loop, close off the tail: `prev->right = nullptr`.
4. The list's real head is `dummy->right`; free `dummy` and return that head.

---

## Code

```cpp
class Solution {
public:
    // Flattens a BST into a singly linked list (only `right` is used as "next"; `left` is
    // explicitly nulled on every node) via Morris inorder traversal, so no recursion stack is
    // needed. A dummy head sidesteps the usual "is this the first node?" check seen in
    // "Convert BT to DLL" — `prev` always has somewhere valid to point from, starting at `dummy`.
    Node* flattenBST(Node* root) {

        Node* dummy = new Node(-1);
        Node* prev = dummy;

        Node* curr = root;

        while(curr) {

            // No left subtree
            if(!curr->left) {

                // Process curr in inorder
                prev->right = curr;
                curr->left = nullptr;
                prev = curr;

                curr = curr->right;
            }

            // Left subtree exists
            else {

                // Find inorder predecessor
                Node* pred = curr->left;

                while(pred->right && pred->right != curr)
                    pred = pred->right;

                // First time visiting curr
                if(!pred->right) {
                    pred->right = curr;   // Morris thread
                    curr = curr->left;
                }

                // Second time visiting curr
                else {
                    pred->right = nullptr; // Remove thread

                    // Process curr in inorder
                    prev->right = curr;
                    curr->left = nullptr;
                    prev = curr;

                    curr = curr->right;
                }
            }
        }

        // Last node should point to nullptr
        prev->right = nullptr;

        Node* head = dummy->right;
        delete dummy;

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
curr=2, prev=dummy: has left(1) -> pred=1, pred->right=null -> thread pred->right=2, curr=1

curr=1, prev=dummy: no left -> dummy->right=1, 1->left=null, prev=1, curr=curr->right=2 (follows thread!)

curr=2, prev=1: has left(1) -> pred=1, pred->right=2==curr -> thread found
  remove thread: pred->right=null
  append: prev(1)->right=2, 2->left=null, prev=2, curr=curr->right=3

curr=3, prev=2: no left -> prev(2)->right=3, 3->left=null, prev=3, curr=curr->right=null -> loop ends

prev(3)->right = null (close tail)
head = dummy->right = node 1
```

Result: `1 -> 2 -> 3`, with every node's `left` cleared to `nullptr`.

---

## Complexity

- **Time:** `O(n)` — each edge traversed at most twice, same as Morris traversal.
- **Space:** `O(1)` extra space (ignoring the single dummy node) — no recursion stack.

---

## Pattern to Remember

```text
flattenBST(root):
  dummy = Node(-1); prev = dummy; curr = root
  while curr:
    if curr.left is null:
      prev.right = curr; curr.left = null; prev = curr; curr = curr.right
    else:
      pred = rightmost node of curr.left subtree (or thread back to curr)
      if pred.right is null: pred.right = curr; curr = curr.left   (thread)
      else: pred.right = null; <same append steps as above>
  prev.right = null
  return dummy.right
```

### Key Idea

> **A dummy head node turns "link the first node specially, then link every subsequent node the normal way" into "link every node the exact same way" — `prev` never needs a null-check before dereferencing, since it always starts out pointing at a valid (if throwaway) node.**
