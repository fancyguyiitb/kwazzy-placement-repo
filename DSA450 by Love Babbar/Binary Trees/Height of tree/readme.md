# Height of a Binary Tree

## Problem

Given the root of a binary tree, find its **height** — the number of nodes on the longest path from the root down to a leaf.

Examples:

```text
      1
     / \
    2   3
   /
  4
→ height = 3   (path 1 -> 2 -> 4)
```

---

## Intuition

The height of a tree rooted at `node` is `1` (for `node` itself) plus whichever of its two subtrees is **taller** — since the longest path from `node` to a leaf must go through whichever child leads to the deepest leaf. This is a direct, textbook post-order recursion: compute both subtrees' heights first, then combine.

---

## Approach

1. Base case: `node == nullptr` — an empty subtree has height `0`.
2. Recursively compute `leftHeight = height(node->left)` and `rightHeight = height(node->right)`.
3. Return `1 + max(leftHeight, rightHeight)` — take the taller subtree (since height measures the *longest* path), then add `1` for the current node itself.

---

## Code

```cpp
class Solution {
  public:
    // Height here = number of nodes on the longest root-to-leaf path (a single leaf node has
    // height 1, matching the `1 + ...` below with both children at height 0).
    int height(Node* node) {
        if (node == nullptr) {
            return 0; // Base case: height of an empty tree is 0
        }
        
        // Recursively calculate the height of left and right subtrees
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);
        
        // The height of the current node is 1 + max of left and right subtree heights
        // (take the taller subtree, since height measures the LONGEST path, then add 1 for this node)
        return 1 + max(leftHeight, rightHeight);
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
height(4): left=height(null)=0, right=height(null)=0 -> 1+max(0,0)=1
height(2): left=height(4)=1, right=height(null)=0    -> 1+max(1,0)=2
height(3): left=height(null)=0, right=height(null)=0 -> 1+max(0,0)=1
height(1): left=height(2)=2, right=height(3)=1        -> 1+max(2,1)=3
```

`height(root)` returns **3**.

---

## Complexity

- **Time:** `O(n)` — every node visited exactly once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height (`O(log n)` for a balanced tree, `O(n)` worst case for a skewed one).

---

## Pattern to Remember

```text
height(node):
  node == null: 0
  else: 1 + max(height(node.left), height(node.right))
```

### Key Idea

> **Tree height is the textbook example of "solve the subproblems first, then combine with a simple formula" — once both subtrees' heights are known, the parent's height is always just one more than whichever was taller, with no need to track paths or compare anything more elaborate.**
