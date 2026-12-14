# Count BST Nodes in a Range

## Problem

Given the root of a BST and a range `[l, h]`, count how many node values fall within that range (inclusive).

Example:

```text
      10
     /  \
    5    15
   / \     \
  3   7    18
→ getCount(root, 6, 12) = 2   (values 7 and 10)
```

---

## Intuition

A plain binary tree would need to visit every node to answer this. A BST's ordering property lets most of the tree be skipped entirely: if the current node's value is already below `l`, every value in its **left** subtree is even smaller (by the BST invariant), so none of them can be `>= l` either — the entire left subtree can be pruned without looking at it. Symmetrically, if the current value is above `h`, the entire right subtree can be pruned. Only when the current value falls within `[l, h]` does the search genuinely need to explore both sides, since values on either side could still land in range.

---

## Approach

**`getCount(root, l, h)`**:

1. Base case: `root == nullptr` → `0`.
2. If `root->data` is within `[l, h]`: count it (`1`), and recurse into **both** subtrees (either side could still have more in-range values).
3. Else if `root->data < l`: everything in the left subtree is even smaller, so it's entirely out of range — only recurse right.
4. Else (`root->data > h`): everything in the right subtree is even larger, so it's entirely out of range — only recurse left.

---

## Code

```cpp
class Solution {
  public:
    // BST property lets whole subtrees be pruned without visiting them: if the current node's
    // value is already below `l`, its entire LEFT subtree (even smaller values) can't contain
    // anything in range either, so only the right subtree needs checking — and symmetrically for
    // a value above `h`. Only when the current value IS in range does the search need to explore
    // both sides (since values on either side could still fall within [l, h]).
    int getCount(Node *root, int l, int h) {
        if(!root)
            return 0;

        if(root->data >= l && root->data <= h)
            return 1 + getCount(root->left, l, h) + getCount(root->right, l, h); //if root's value is in range, count it and check both subtrees

        else if(root->data < l) // if root's value is less than l, then only right subtree can have nodes in range
            return getCount(root->right, l, h);

        return getCount(root->left, l, h); // if root's value is greater than h, then only left subtree can have nodes in range
    }
};
```

---

## Example

Consider `getCount(root, 6, 12)` on:

```text
      10
     /  \
    5    15
   / \     \
  3   7    18
```

```text
getCount(10, 6, 12): 10 in [6,12] -> count 1 + getCount(5,...) + getCount(15,...)

  getCount(5, 6, 12): 5 < 6 -> only right subtree can have in-range values
    getCount(7, 6, 12): 7 in [6,12] -> count 1 + getCount(null) + getCount(null) = 1
  -> returns 1

  getCount(15, 6, 12): 15 > 12 -> only left subtree can have in-range values
    getCount(null, 6, 12): -> 0
  -> returns 0

total = 1 (for 10) + 1 (from 5's subtree, i.e. node 7) + 0 (from 15's subtree) = 2
```

`getCount(root, 6, 12)` returns **2** (values `7` and `10`).

---

## Complexity

- **Time:** `O(h + k)` where `h` is the tree's height and `k` is the number of nodes in range — in the worst case `O(n)`, but typically much faster since entire out-of-range subtrees are skipped without being visited.
- **Space:** `O(h)` recursion stack.

---

## Pattern to Remember

```text
getCount(node, l, h):
  node == null: 0
  l <= node.data <= h: 1 + getCount(node.left, l, h) + getCount(node.right, l, h)
  node.data < l: getCount(node.right, l, h)   (left subtree entirely too small, skip it)
  node.data > h: getCount(node.left, l, h)    (right subtree entirely too large, skip it)
```

### Key Idea

> **A BST's ordering invariant doesn't just help with point lookups — it also lets range queries prune entire subtrees as "guaranteed out of range" without visiting a single node inside them, which is the same principle behind range queries in any sorted structure (like binary-searching for both boundaries of a sorted array).**
