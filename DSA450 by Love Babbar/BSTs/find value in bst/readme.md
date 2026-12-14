# Find a Value in a BST

## Problem

Given the root of a BST and a target value, determine whether that value exists in the tree.

Example:

```text
      5
     / \
    3   8
   / \
  2   4
→ findInBST(root, 4) = true
→ findInBST(root, 7) = false
```

---

## Intuition

A BST's defining property — everything in a node's left subtree is smaller, everything in its right subtree is larger — means the search never needs to check both children. At each node, comparing `target` to the current value immediately tells you which single subtree (if any) could possibly contain it.

---

## Approach

1. Base case: `root == nullptr` → `false` (reached a dead end without finding it).
2. If `root->data == target`, found it → `true`.
3. If `target < root->data`, it can only be in the left subtree → recurse left.
4. Otherwise (`target > root->data`), it can only be in the right subtree → recurse right.

---

## Code

```cpp
class Solution {
    public:
        // BST property lets the search discard an entire subtree at every step: if target is
        // smaller than the current node, it can only exist (if at all) in the left subtree, and
        // likewise for the right — no need to check both sides like a plain binary tree search would.
        bool findInBST(Node* root, int target) {
            if(!root)
                return false;

            if(root->data == target)
                return true;

            if(target < root->data)
                return findInBST(root->left, target);
            
            return findInBST(root->right, target);
        }
};
```

---

## Example

Consider `findInBST(root, 4)` on:

```text
      5
     / \
    3   8
   / \
  2   4
```

```text
findInBST(5, 4): 4 < 5 -> recurse left
findInBST(3, 4): 4 > 3 -> recurse right
findInBST(4, 4): 4 == 4 -> return true
```

---

## Complexity

- **Time:** `O(h)`, where `h` is the tree's height (`O(log n)` for a balanced BST, `O(n)` worst case for a skewed one) — only one path from root to the target (or a dead end) is ever explored.
- **Space:** `O(h)` recursion stack.

---

## Pattern to Remember

```text
findInBST(node, target):
  node == null: false
  node.data == target: true
  target < node.data: findInBST(node.left, target)
  else: findInBST(node.right, target)
```

### Key Idea

> **Searching a BST is binary search on a tree instead of an array — the ordering invariant eliminates half the remaining tree at every step, which is exactly what makes a BST asymptotically faster to search than a plain binary tree.**
