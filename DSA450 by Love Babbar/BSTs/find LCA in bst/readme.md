# Lowest Common Ancestor in a BST

## Problem

Given the root of a BST and two values `n1`, `n2` known to exist in it, find their Lowest Common Ancestor.

Example:

```text
      6
     / \
    2   8
   / \
  0   4
     / \
    3   5
→ lca(root, 2, 8) = 6
→ lca(root, 2, 4) = 2
```

Cross-references [Find lca in bt](../../Binary%20Trees/Find%20lca%20in%20bt/readme.md) — the general binary-tree version, which needs a full post-order search; the BST property here makes the problem much simpler.

---

## Intuition

In a general binary tree, finding the LCA requires searching both subtrees and combining results. In a **BST**, the ordering invariant does the work instead: starting from the root and walking down, the LCA is exactly the **first node where the search paths to `n1` and `n2` diverge** — which happens exactly at the first node whose value falls *between* `n1` and `n2` (inclusive of being one of them). As long as both targets are on the same side (both smaller, or both larger) of the current node, they're still together in the same subtree, so the search can simply descend into that subtree.

---

## Approach

1. Base case: `root == nullptr` → `nullptr`.
2. If both `n1` and `n2` are **less than** `root->data`, both live in the left subtree → recurse left.
3. If both are **greater than** `root->data`, both live in the right subtree → recurse right.
4. Otherwise — one is `<= root->data` and the other `>= root->data` (including the case where `root->data` equals one of them) — the search paths have just diverged (or `root` *is* one of the targets, making it its own ancestor) → `root` is the LCA.

---

## Code

```cpp
class Solution {
    public:   
        // BST property makes LCA much simpler than in a general binary tree (compare to
        // "Find lca in bt", which needs a full post-order search): the LCA is the first node
        // encountered, walking down from the root, whose value falls BETWEEN n1 and n2 — that's
        // exactly the point where the search path to n1 and the search path to n2 diverge.
        // If both targets are smaller than the current node, both live in the left subtree (so
        // recurse left); if both are larger, both live in the right subtree; otherwise (one on
        // each side, or the current node IS one of the targets) this node is the split point.
        Node* lca(Node* root, int n1, int n2) {
            if(!root)
                return nullptr;

            if(root->data > n1 && root->data > n2)
                return lca(root->left, n1, n2);
            if(root->data < n1 && root->data < n2)
                return lca(root->right, n1, n2);
            
            return root;
        }
};
```

---

## Example

Consider `lca(root, 2, 4)` on:

```text
      6
     / \
    2   8
   / \
  0   4
     / \
    3   5
```

```text
lca(6, 2, 4): 6 > 2 and 6 > 4 -> both smaller -> recurse left
lca(2, 2, 4): 2 is not > 2 (equal) -> doesn't satisfy "both greater" or "both smaller" -> return 2
```

`lca(root, 2, 4)` returns **node 2** (it IS one of the targets, and also an ancestor of 4).

Now `lca(root, 2, 8)`:

```text
lca(6, 2, 8): 6 > 2 but 6 is NOT > 8 -> not "both smaller"; 6 < 8 but 6 is NOT < 2 -> not "both greater"
              -> one on each side -> return 6
```

`lca(root, 2, 8)` returns **node 6**.

---

## Complexity

- **Time:** `O(h)`, where `h` is the tree's height — only a single downward path is explored.
- **Space:** `O(h)` recursion stack (or `O(1)` if rewritten iteratively, since there's no need to combine results from both subtrees here).

---

## Pattern to Remember

```text
lca(node, n1, n2):
  node == null: null
  node.data > n1 and node.data > n2: lca(node.left, n1, n2)
  node.data < n1 and node.data < n2: lca(node.right, n1, n2)
  else: return node   (search paths have diverged — this is the split point)
```

### Key Idea

> **A BST's ordering turns LCA from a "search both subtrees and combine" problem into a "follow one path down and stop at the divergence point" problem — the comparison `n1 < node.data < n2` (or vice versa) directly identifies that divergence point, with no need to ever explore the "wrong" subtree.**
