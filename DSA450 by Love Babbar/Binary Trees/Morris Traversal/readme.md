# Morris Inorder Traversal

## Problem

Given the root of a binary tree, return its inorder traversal **without using recursion or an explicit stack** — using only `O(1)` extra space.

Example:

```text
      4
     / \
    2   6
   / \ / \
  1  3 5  7
→ [1, 2, 3, 4, 5, 6, 7]
```

---

## Intuition

A normal recursive/stack-based inorder traversal needs `O(h)` extra space to remember "where to come back to" after finishing a left subtree. Morris traversal eliminates that by **temporarily storing the comeback point inside the tree itself**: before descending into `curr`'s left subtree, it finds `curr`'s **inorder predecessor** (the rightmost node of that left subtree) and threads that predecessor's otherwise-unused `right` pointer back to `curr`. Later, when the traversal naturally walks back to that predecessor and finds the thread, it knows it has just finished `curr`'s left subtree — so it removes the thread (restoring the original tree) and visits `curr`.

---

## Approach

Maintain a `curr` pointer starting at `root`. While `curr` isn't null:

1. **No left child:** nothing left to process before `curr` — visit it, move to `curr->right`.
2. **Has a left child:** find `curr`'s inorder predecessor `prev` by walking right from `curr->left` until hitting a node with no right child, or a thread (`prev->right == curr`).
   - **No thread yet** (`!prev->right`): create one — `prev->right = curr` — then descend into `curr->left` (its left subtree needs processing first; `curr` isn't visited yet).
   - **Thread already exists:** this means the traversal has returned to `curr` after fully processing its left subtree. Remove the thread (`prev->right = nullptr`, restoring the tree), visit `curr`, then move to `curr->right`.

---

## Bug found and fixed

**Return-type mismatch — compile error:** `flatten` was declared `void`, but its body builds a `vector<int> ans` and ends with `return ans;`. This is a hard compile error (`return-statement with a value, in function returning 'void'`), confirmed via `g++`.

The traversal logic itself was already correct — only the declared return type was wrong. **Fix:** changed the signature to `vector<int> flatten(Node* root)`.

**Re-verified** by compiling and running against the example tree above: produced the correct sorted inorder `[1, 2, 3, 4, 5, 6, 7]`, and confirmed the tree's structure is fully restored afterward (no leftover threads — `root->left->right` correctly points back to node `3`, not to `root` itself).

---

## Code

```cpp
class Solution {
    public:
        // Morris Inorder Traversal: visits every node in inorder WITHOUT recursion or an explicit
        // stack, by temporarily threading each node's inorder predecessor's right pointer back to
        // itself, then undoing the thread once it's been used — giving O(1) extra space instead of
        // the usual O(h) recursion/stack space.
        //
        // BUG FIX: this function was declared `void` but its body builds `ans` and does
        // `return ans;` — a return-type mismatch that fails to compile ("return-statement with a
        // value, in function returning 'void'", confirmed via g++). The traversal logic itself
        // was already correct; only the declared return type needed fixing to vector<int>.
        vector<int> flatten(Node* root) {
            Node* curr = root;
            vector<int> ans;

            while(curr) {
                if(!curr->left) {
                    // no left subtree left to process -> visit this node, move right
                    ans.push_back(curr->data);
                    curr = curr->right;
                }

                else {
                    // find curr's inorder predecessor: the rightmost node in curr's left subtree
                    Node* prev = curr->left;

                    while(prev->right && prev->right != curr) 
                        prev = prev->right;

                    if(!prev->right) {
                        // no thread yet: create one pointing back to curr, then descend left
                        // (curr isn't visited yet — its left subtree must be processed first)
                        prev->right = curr;
                        curr = curr->left;
                    }

                    else {
                        // thread already exists -> we've finished curr's left subtree and have
                        // returned to curr via the thread: remove the thread (restore the tree),
                        // visit curr now, then move right
                        prev->right = nullptr;
                        ans.push_back(curr->data);
                        curr = curr->right;
                    }
                }
            }

            return ans;
        }
};
```

---

## Example

Consider a small tree `1 -> left=2, 2 -> right=3` (to show threading explicitly):

```text
    1
   /
  2
   \
    3
```

```text
curr=1: has left(2) -> find predecessor: prev starts at 2, prev->right=3 (not curr=1, not null)
        -> prev=3; prev->right=null -> no thread yet -> prev->right=1 (THREAD), curr=curr->left=2

curr=2: has no left -> visit 2 -> ans=[2]; curr=curr->right=3

curr=3: has no left -> visit 3 -> ans=[2,3]; curr=curr->right=1 (follows the thread!)

curr=1: has left(2) -> find predecessor: prev=2, prev->right=3 (not curr, not null) -> prev=3
        prev->right=1==curr -> thread found -> remove it (prev->right=null)
        visit 1 -> ans=[2,3,1]; curr=curr->right=null -> loop ends
```

Final result: **`[2, 3, 1]`** — correct inorder of this tree (left subtree `2,3` fully, then root `1`).

---

## Complexity

- **Time:** `O(n)` — each edge in the tree is traversed at most twice (once to create the thread, once to find and remove it), so still linear overall despite the nested-looking predecessor search.
- **Space:** `O(1)` extra space — this is the entire point of Morris traversal, no recursion stack or explicit stack needed.

---

## Pattern to Remember

```text
morrisInorder(root):
  curr = root; ans = []
  while curr:
    if curr.left is null:
      visit curr; curr = curr.right
    else:
      prev = rightmost node of curr.left subtree (or until hitting a thread back to curr)
      if prev.right is null:
        prev.right = curr   (create thread)
        curr = curr.left
      else:
        prev.right = null   (remove thread, restore tree)
        visit curr
        curr = curr.right
```

### Key Idea

> **Morris traversal trades the usual "remember where to come back to" stack for "leave a temporary note in the tree itself" — a thread from the predecessor's unused right pointer back to the current node — achieving true O(1) space at the cost of briefly (and safely) mutating the tree's structure mid-traversal.**
