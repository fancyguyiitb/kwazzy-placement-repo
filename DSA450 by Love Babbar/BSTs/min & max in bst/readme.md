# Minimum and Maximum in a BST

## Problem

Given the root of a non-empty BST, find its minimum and maximum values.

Example:

```text
      5
     / \
    3   8
   / \
  2   4
→ minInBST = 2, maxInBST = 8
```

---

## Intuition

A BST's ordering invariant pins down exactly where the extremes live: the **minimum** is always reachable by repeatedly going **left** from the root (each left step moves to a strictly smaller value), and the **maximum** is always reachable by repeatedly going **right**. No comparisons against stored values are needed — just walk until a child is missing.

---

## Approach

**`minInBST(root)`:** start at `root`, repeatedly move to `curr->left` while it exists, then return `curr->data`.

**`maxInBST(root)`:** mirror image — repeatedly move to `curr->right` while it exists, then return `curr->data`.

Both assume `root` is non-null — an empty BST has no defined minimum or maximum, so the caller is expected to guarantee a non-empty tree (the usual contract for this problem).

---

## Code

```cpp
class Solution {
    public:    
        // BST property: the maximum value is always the rightmost node (keep going right as far
        // as possible), and the minimum is always the leftmost node. No comparisons needed beyond
        // "does a child exist" — the tree's own ordering invariant does all the work.
        // NOTE: assumes `root` is non-null (an empty BST has no defined min/max); the caller is
        // expected to guarantee this, matching this problem's usual contract.
        int maxInBST(Node* root) {
            Node* curr = root;
            while(curr->right)
                curr = curr->right;
            return curr->data;
        }

        int minInBST(Node* root) {
            Node* curr = root;
            while(curr->left)
                curr = curr->left;
            return curr->data;
        }
};
```

---

## Example

Consider:

```text
      5
     / \
    3   8
   / \
  2   4
```

```text
minInBST: curr=5 -> curr=3 (5.left) -> curr=2 (3.left) -> 2.left=null -> return 2
maxInBST: curr=5 -> curr=8 (5.right) -> 8.right=null -> return 8
```

---

## Complexity

- **Time:** `O(h)`, where `h` is the tree's height.
- **Space:** `O(1)` — purely iterative, no recursion stack.

---

## Pattern to Remember

```text
minInBST(root): walk left until no left child, return that node's value
maxInBST(root): walk right until no right child, return that node's value
```

### Key Idea

> **"Leftmost node" and "rightmost node" ARE the minimum and maximum in a BST by definition of the ordering invariant — no value comparisons are ever needed, just following child pointers to their natural end.**
