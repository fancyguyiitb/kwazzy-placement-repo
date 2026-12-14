# Check if a Binary Tree is a Mirror of Itself (Symmetric Tree)

## Problem

Given the root of a binary tree, check whether it is a **mirror image of itself** across its center — i.e. its left subtree is the mirror reflection of its right subtree.

Examples:

```text
      1                    1
     / \                  / \
    2   2                2   2
   / \ / \                \   \
  3  4 4  3                3   3
→ symmetric (true)      → NOT symmetric (false)
```

---

## Intuition

A tree is symmetric exactly when its left and right subtrees are **mirror images** of each other. Two trees are mirrors of each other when: their roots match, the **first tree's left** matches the **second tree's right** (the "outer" pair), and the **first tree's right** matches the **second tree's left** (the "inner" pair). This crossed pairing — not a plain left-left/right-right comparison — is exactly what checking for "same structure" vs. "mirrored structure" differ on.

---

## Approach

**`isSymmetric(root)`**:
1. An empty tree, or a tree with no children at all, is trivially symmetric → `true`.
2. Otherwise, check whether `root->left` and `root->right` are mirrors of each other via `solve`.

**`solve(root1, root2)`** — checks whether two (sub)trees are mirror images of each other:
1. Both null → `true` (two empty trees are trivially mirrors).
2. Exactly one null → `false` (shape mismatch).
3. Otherwise: `root1->val == root2->val` **and** `solve(root1->left, root2->right)` (outer pair) **and** `solve(root1->right, root2->left)` (inner pair).

---

## Code

```cpp
class Solution {
public:
    // A tree is symmetric if its left subtree is a mirror image of its right subtree.
    bool isSymmetric(TreeNode* root) {
        //singular tree is symmetric!
        if(!root || (!root->left && !root->right))
            return true;
        
        return solve(root->left, root->right);
    }

    //boolea function to check if two trees are mirror of each other or not
    bool solve(TreeNode* root1, TreeNode* root2) {
        //if both simultaneously null, return true
        if(!root1 && !root2)
            return true;

        if((!root1 && root2) || (root1 && !root2))
            return false;

        // Two trees are mirrors of each other when: their roots match, AND root1's left mirrors
        // root2's right (the "outer" pair), AND root1's right mirrors root2's left (the "inner"
        // pair) — this crossed pairing is what distinguishes a mirror check from a plain
        // same-tree/identical-structure check (which would instead compare left-left, right-right).
        return (root1->val == root2->val) && solve(root1->left, root2->right) && solve(root1->right, root2->left);
    }
};
```

---

## Example

Consider the symmetric tree:

```text
      1
     / \
    2   2
   / \ / \
  3  4 4  3
```

```text
isSymmetric(1): root->left=2(a), root->right=2(b) exist -> solve(2a, 2b)

solve(2a, 2b): vals match (2==2)
  solve(2a.left=3, 2b.right=3) -> both leaves, vals match, children null -> true
  solve(2a.right=4, 2b.left=4) -> both leaves, vals match, children null -> true
  -> true

isSymmetric returns true
```

Now the asymmetric tree:

```text
      1
     / \
    2   2
     \   \
      3   3
```

```text
isSymmetric(1): solve(2a, 2b)

solve(2a, 2b): vals match
  solve(2a.left=null, 2b.right=3) -> one null, one not -> false

solve returns false (short-circuits, inner solve(2a.right=3, 2b.left=null) never even needs to run
  for the final answer, though && does evaluate left-to-right so it would run next if not for
  short-circuit evaluation on the false outer result)

isSymmetric returns false
```

---

## Complexity

- **Time:** `O(n)` — every node visited at most once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(t1, t2):
  t1 == null && t2 == null: true
  exactly one is null: false
  t1.val == t2.val && solve(t1.left, t2.right) && solve(t1.right, t2.left)
```

### Key Idea

> **A mirror check is a same-tree check with the two recursive calls' arguments deliberately crossed — comparing `t1.left` against `t2.right` (and vice versa) instead of against `t2.left` — that single swap is the entire difference between "are these identical" and "are these mirror images."**
