# Convert a Binary Tree to a Sum Tree

## Problem

Given a binary tree, convert it **in place** into a "sum tree" — every node's new value becomes the sum of all values in its **original** left and right subtrees (excluding itself). Leaf nodes become `0`.

Examples:

```text
      10
     /  \
    -2    6
   /  \   / \
  8   -4 7   5

→
      20
     /  \
     4    12
    / \   / \
   0   0 0   0
```

---

## Intuition

A **post-order** traversal handles this naturally: a node's new value depends on its children's *original* subtree sums, which need to be known *before* the node itself is overwritten. The tricky part is that this is done **in place** — once a node's value is overwritten with its new sum-tree value, its original value is gone. So each recursive call needs to return the **original total** of its subtree (current node's original value + both subtrees' original sums) — that's exactly what the parent needs to compute its own new value, since simply reading the (already-overwritten) `root->data` after the recursive call would lose the current node's own original contribution.

---

## Approach

**`solve(root)`** returns the sum of the **original** (pre-conversion) subtree rooted at `root`:

1. Base case: `root == nullptr` → `0`.
2. Save `currVal = root->data` *before* it gets overwritten.
3. Recursively get `leftSum = solve(root->left)` and `rightSum = solve(root->right)` — each is the original total of that subtree (already fully converted on the way back up, but the *return value* still carries the pre-conversion total).
4. Overwrite `root->data = leftSum + rightSum` — the actual sum-tree conversion for this node.
5. Return `currVal + root->data` (which equals `currVal + leftSum + rightSum`) — the original total for this whole subtree, needed by the parent.

**`toSumTree(root)`** just kicks off `solve(root)` and discards the top-level return value (nothing needs it, since the root has no parent).

---

## Code

```cpp
class Solution {
  public:
    // Converts the tree in place so every node's value becomes the sum of all values in its
    // ORIGINAL left and right subtrees (excluding itself).
    void toSumTree(Node *root) {
        solve(root);
    }

    // solve(root) returns the sum of the ORIGINAL (pre-conversion) subtree rooted at `root` — this
    // return value is what the PARENT needs to correctly compute its own new value, since
    // root->data gets overwritten below and would otherwise lose the original currVal contribution.
    int solve(Node* root) {
        if(!root)
            return 0;

        int currVal = root->data;

        // leftSum/rightSum are each the ORIGINAL total of their respective subtree, returned by the
        // recursive calls before those subtrees' own values got overwritten
        int leftSum = solve(root->left);
        int rightSum = solve(root->right);

        root->data = leftSum + rightSum;

        return currVal + root->data; // Return the sum of the original value and the new value
    }
};
```

---

## Example

Consider:

```text
      10
     /  \
    -2    6
   /  \   / \
  8   -4 7   5
```

```text
solve(8):  currVal=8,  left=0, right=0 -> 8->data=0;  returns 8+0=8
solve(-4): currVal=-4, left=0, right=0 -> -4->data=0; returns -4+0=-4

solve(-2): currVal=-2, leftSum=solve(8)=8, rightSum=solve(-4)=-4
           -2->data = 8+(-4) = 4
           returns -2+4 = 2

solve(7):  currVal=7, left=0, right=0 -> 7->data=0; returns 7
solve(5):  currVal=5, left=0, right=0 -> 5->data=0; returns 5

solve(6):  currVal=6, leftSum=solve(7)=7, rightSum=solve(5)=5
           6->data = 7+5 = 12
           returns 6+12 = 18

solve(10): currVal=10, leftSum=solve(-2)=2, rightSum=solve(6)=18
           10->data = 2+18 = 20
           returns 10+20 = 30 (discarded, root has no parent)
```

Final tree:

```text
      20
     /  \
     4    12
    / \   / \
   0   0 0   0
```

---

## Complexity

- **Time:** `O(n)` — single post-order pass, every node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node):
  node == null: 0
  currVal = node.data                      (save BEFORE overwriting)
  leftSum = solve(node.left)
  rightSum = solve(node.right)
  node.data = leftSum + rightSum            (the actual conversion)
  return currVal + node.data                (original total, for the parent)
```

### Key Idea

> **When an in-place transformation destroys information a later step still needs, the recursive return value is the natural place to smuggle that information back out — here, the "original subtree total" has to survive past the point where the node's own stored value gets overwritten, and the return value is exactly what carries it to the caller that still needs it.**
