# Diameter of a Binary Tree

## Problem

Given the root of a binary tree, find its **diameter** — the number of nodes on the longest path between any two nodes in the tree (the path doesn't need to pass through the root).

Examples:

```text
      1
     / \
    2   3
   /
  4
→ diameter = 4   (path 4 -> 2 -> 1 -> 3)
```

This builds on [Height of a Binary Tree](../Height%20of%20tree/readme.md) — the diameter computation needs each subtree's height as a building block.

---

## Intuition

For any node, the longest path **passing through it** is `1 + (left subtree's height) + (right subtree's height)` — go all the way down the taller side of the left subtree, through this node, then all the way down the taller side of the right subtree. But the overall tree's true diameter might not pass through the root at all — it could be entirely contained within one subtree. So at every node, three candidates need comparing: the path through this node, the best diameter already found in the left subtree, and the best diameter already found in the right subtree.

Computing height separately for every node (as a naive first attempt might) costs `O(n)` *per node*, giving `O(n^2)` overall. The fix: since height is needed at every node anyway (to evaluate "diameter through this node"), compute **diameter and height together** in a single `O(n)` post-order pass — each recursive call returns both values as a pair.

---

## Approach

**`diameterHelper(root)`** returns `{diameter of this subtree, height of this subtree}`:

1. Base case: `root == nullptr` → `{0, 0}`.
2. Recursively get `left = diameterHelper(root->left)` and `right = diameterHelper(root->right)`.
3. Three diameter candidates:
   - `op1 = 1 + left.second + right.second` — the path through the current root.
   - `op2 = left.first` — the best diameter already found entirely within the left subtree.
   - `op3 = right.first` — the best diameter already found entirely within the right subtree.
4. `diameter = max(op1, op2, op3)`.
5. `height = 1 + max(left.second, right.second)` — the usual height formula (same as the standalone height problem).
6. Return `{diameter, height}`.

**`diameter(root)`** just calls `diameterHelper(root).first`.

---

## Code

```cpp
class Solution {
    public:
        // Diameter = number of nodes on the longest path between any two nodes (not necessarily
        // through the root). The naive approach recomputes height repeatedly (O(n) per node,
        // O(n^2) total) — this version computes diameter AND height together in a single O(n)
        // post-order pass, since height is needed at every node anyway to evaluate "diameter
        // through this node".
        int diameter(Node* root) {
            return diameterHelper(root).first;
        }

        // returns {diameter of this subtree, height of this subtree} together
        pair<int, int> diameterHelper(Node* root) {
            if(!root)
                return {0, 0};

            auto left = diameterHelper(root->left);
            auto right = diameterHelper(root->right);

            int op1 = 1 + left.second + right.second; // Diameter passing through the root
            int op2 = left.first; // Diameter in the left subtree
            int op3 = right.first; // Diameter in the right subtree

            // the true diameter might not pass through the root at all — it could be entirely
            // within one subtree — so all 3 candidates must be compared, not just op1
            int diameter = max({op1, op2, op3});
            int height = 1 + max(left.second, right.second); // Height of the current node
            return {diameter, height};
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
diameterHelper(4): left={0,0}, right={0,0}
  op1=1+0+0=1, op2=0, op3=0 -> diameter=1, height=1+max(0,0)=1 -> returns {1,1}

diameterHelper(2): left=diameterHelper(4)={1,1}, right={0,0}
  op1=1+1+0=2, op2=1, op3=0 -> diameter=2, height=1+max(1,0)=2 -> returns {2,2}

diameterHelper(3): left={0,0}, right={0,0}
  op1=1, op2=0, op3=0 -> diameter=1, height=1 -> returns {1,1}

diameterHelper(1): left=diameterHelper(2)={2,2}, right=diameterHelper(3)={1,1}
  op1=1+2+1=4, op2=2, op3=1 -> diameter=max(4,2,1)=4, height=1+max(2,1)=3 -> returns {4,3}
```

`diameter(root)` returns **4** — the path `4 -> 2 -> 1 -> 3`.

---

## Complexity

- **Time:** `O(n)` — single post-order pass, each node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
diameterHelper(node):
  node == null: {0, 0}
  left = diameterHelper(node.left); right = diameterHelper(node.right)
  diameter = max(1 + left.height + right.height, left.diameter, right.diameter)
  height = 1 + max(left.height, right.height)
  return {diameter, height}
```

### Key Idea

> **Whenever a tree problem needs both a node's own property (height) and a derived global property (diameter) that depends on it, computing both together in one pass avoids the classic `O(n^2)` trap of recomputing the dependency fresh at every node — the key insight is noticing that height is needed everywhere diameter is, so they're naturally computed in the same traversal.**
