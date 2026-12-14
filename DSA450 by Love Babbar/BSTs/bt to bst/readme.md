# Convert a Binary Tree to a BST

## Problem

Given the root of a binary tree (with arbitrary, not necessarily BST-ordered, values), transform it into a valid BST **without changing its shape** — only the values at each node may change.

Example:

```text
      10
     /  \
    30   15
   /       \
  20        5
→
      15
     /  \
    10   20
   /       \
  5         30
```

Cross-references [Convert normal bst to balanced bst](../Convert%20normal%20bst%20to%20balanced%20bst/readme.md) — the opposite kind of fix: that problem keeps the *values* and rebuilds the *shape*; this problem keeps the *shape* and reassigns the *values*.

---

## Intuition

A BST's defining property is really just "an inorder traversal visits the nodes in ascending order." So to turn any binary tree into a BST while preserving its exact shape: collect every value in the tree (order doesn't matter yet — the tree isn't a BST, so any traversal that visits every node once works; inorder is just convenient since the next step also uses it), **sort** those values, then write them back into the tree following an inorder walk. Since the values are now sorted and they're being assigned in inorder-visit-order, the result satisfies the BST property by construction — the tree's physical shape never changes, only which value lives at which node.

---

## Approach

**`binaryTreeToBST(root)`**:
1. Collect all node values into `in` via `inorder` (any full traversal would do here, since the tree isn't ordered yet).
2. Sort `in`.
3. Walk the tree again via `populate`, assigning sorted values back in inorder order.
4. Return `root` (shape unchanged, values now BST-ordered).

**`populate(root, in, idx)`** — inorder walk that overwrites `root->data` with `in[idx]` and increments `idx`, so the first node visited gets the smallest sorted value, the second gets the next smallest, and so on.

---

## Code

```cpp
class Solution {
  public:
    // Unlike "Convert normal bst to balanced bst" (which rebuilds the TREE STRUCTURE but keeps
    // the same values), this problem keeps the original tree's SHAPE unchanged and instead
    // reassigns which VALUE goes in which node. Collect all values (in any order — the tree isn't
    // a BST yet, so an inorder walk here is just a convenient way to visit every node once),
    // sort them, then write the sorted values back in via an inorder walk — writing values back
    // in ascending inorder-visit-order is exactly what makes the result satisfy the BST property,
    // since inorder visit order IS what a BST's left-root-right ordering constraint describes.
    Node *binaryTreeToBST(Node *root) {
        //find inoder, sort and update the nodes
        vector<int> in;
        inorder(root, in);
        sort(in.begin(), in.end());
        int idx = 0;
        populate(root, in, idx);
        return root;
    }
    void inorder(Node* root, vector<int> &in) {
        if(!root)
            return;
        inorder(root->left, in);
        in.push_back(root->data);
        inorder(root->right, in);
    }
    // Writes the sorted values back into the tree in the SAME order they'll be inorder-visited —
    // since `in` is sorted, the node visited first gets the smallest value, and so on, which
    // directly establishes the BST ordering property across the (unchanged) existing tree shape.
    void populate(Node* root, vector<int> &in, int &idx) {
        if(!root)
            return;
        populate(root->left, in, idx);
        root->data = in[idx++];
        populate(root->right, in, idx);
    }
};
```

---

## Example

Consider:

```text
      10
     /  \
    30   15
   /       \
  20        5
```

```text
inorder(root) collects, visiting left-root-right at every node: [20, 30, 10, 15, 5]
sort -> [5, 10, 15, 20, 30]
```

Tracing `populate` on the original shape (node labels below refer to each node's ORIGINAL value, to track positions as they get overwritten):

```text
populate(10): 
  populate(30):
    populate(20): no children -> 20.data = sorted[0] = 5; idx=1
    30.data = sorted[1] = 10; idx=2
    populate(null): nothing
  10.data = sorted[2] = 15; idx=3
  populate(15):
    populate(null): nothing
    15.data = sorted[3] = 20; idx=4
    populate(5):
      no children -> 5.data = sorted[4] = 30; idx=5
```

Resulting tree (same shape, new values):

```text
      15
     /  \
    10   20
   /       \
  5         30
```

Checking: inorder of this result is `5, 10, 15, 20, 30` — sorted, confirming it's a valid BST.

---

## Complexity

- **Time:** `O(n log n)` — dominated by the sort; both traversals are `O(n)`.
- **Space:** `O(n)` for the `in` array, plus `O(h)` recursion stack.

---

## Pattern to Remember

```text
binaryTreeToBST(root):
  in = inorder(root)         (collect every value, any order visited is fine here)
  sort(in)
  idx = 0
  populate(root, in, idx):   (inorder walk, writing in[idx++] into each node)
```

### Key Idea

> **A BST's ordering constraint is entirely captured by "inorder traversal is sorted" — so any binary tree can be turned into a BST of the exact same shape by sorting its values and writing them back in along an inorder walk, with no need to rearrange a single pointer.**
