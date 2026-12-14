# Create Mirror of a Binary Tree (Invert Binary Tree)

## Problem

Given the root of a binary tree, invert it in place — every node's left and right children are swapped, recursively, at every level — and return the root.

Example:

```text
      4                    4
     / \                  / \
    2   7     ->          7   2
   / \ / \                / \ / \
  1  3 6  9              9  6 3  1
```

Cross-references [Check if mirror tree](../Check%20if%20mirror%20tree/readme.md) (checks mirror symmetry) and [Convert binary tree to sum tree](../Covert%20binary%20tree%20to%20sum%20tree/readme.md) (another in-place tree transformation).

---

## Intuition

Inverting a tree means: at every single node, swap its two children. Since "swap the children" is a local, per-node operation, a simple recursion that swaps at the current node and then recurses into both (now-swapped) subtrees handles the entire tree.

---

## Approach

1. Base case: `root == nullptr`, or `root` is a leaf (no children to swap) → return `root` unchanged.
2. Swap `root->left` and `root->right`.
3. Recurse into `root->left` and `root->right` — note these now point to what was originally the *opposite* subtree, since the swap already happened.
4. Return `root`.

---

## Code

```cpp
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        //recursively swap left and right pointers and return root;

        //base case: null roots and leaf nodes remain the same
        if(!root || (!root->left && !root->right))
            return root;

        swap(root->left, root->right);

        // recurse into the (now-swapped) children — this must happen AFTER the swap above, since
        // root->left/root->right have already been flipped by the time these calls run
        if(root->left)
            invertTree(root->left);
        if(root->right)
            invertTree(root->right);

        return root;
    }
};
```

---

## Example

Consider:

```text
      1
     / \
    2   3
   /
  4
```

```text
invertTree(1): swap(1.left=2, 1.right=3) -> 1.left=3, 1.right=2
  invertTree(3): leaf -> unchanged
  invertTree(2): swap(2.left=4, 2.right=null) -> 2.left=null, 2.right=4
    invertTree(4): leaf -> unchanged
```

Result:

```text
      1
     / \
    3   2
         \
          4
```

---

## Complexity

- **Time:** `O(n)` — every node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
invertTree(node):
  node == null or leaf: return node
  swap(node.left, node.right)
  invertTree(node.left)    // the NEW left (originally the right subtree)
  invertTree(node.right)   // the NEW right (originally the left subtree)
  return node
```

### Key Idea

> **Inverting a whole tree is just "swap children" applied independently at every node — there's no need to think about the tree globally; the recursion handles arbitrary depth by doing the local swap-and-recurse at each node, in either pre-order or post-order (the swap can happen before or after the recursive calls with the same end result, since left/right are only ever swapped with each other, never read-then-used mid-recursion).**
