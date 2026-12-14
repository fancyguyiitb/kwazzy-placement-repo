# Kth Smallest Element in a BST

## Problem

Given the root of a BST and an integer `k`, find the `k`-th smallest value in the tree.

Example:

```text
      5
     / \
    3   8
   / \
  2   4
→ kthSmallest(root, 3) = 4   (sorted order: 2, 3, 4, 5, 8 -> 3rd smallest is 4)
```

Cross-references [Kth largest in bst](../Kth%20largest%20in%20bst/readme.md) — mirror image, using reverse inorder instead.

---

## Intuition

A BST's **inorder traversal** (left, node, right) visits every value in strictly ascending order — this is the defining property that makes a BST a BST. So the `k`-th smallest value is simply the `k`-th node visited by an inorder traversal; no sorting or extra data structure is needed.

---

## Approach

**`solve(root, k, cnt, ans)`**, inorder, with `cnt` (nodes visited so far) and `ans` passed by reference:

1. Base case: `root == nullptr` → return.
2. Recurse left first.
3. Increment `cnt`. If `cnt == k`, this node is the answer — record `ans = root->data` and return (no need to visit anything further).
4. Otherwise, recurse right.

**`kthSmallest(root, k)`** initializes `ans = -1`, `cnt = 0` and kicks off `solve`.

---

## Code

```cpp
class Solution {
  public:
    // Inorder traversal of a BST visits values in ASCENDING order, so the k-th node visited is
    // exactly the k-th smallest value — no sorting needed, the tree's own structure does it.
    int kthSmallest(Node *root, int k) {
        int ans = -1, cnt = 0;
        solve(root, k, cnt, ans);
        return ans;
    }

    void solve(Node* root, int k, int &cnt, int &ans) {
        if(!root)
            return;
        //L
        solve(root->left, k, cnt, ans);
        //N
        ++cnt;
        if(cnt == k) {
            ans = root->data;
            return;
        }
        //R
        solve(root->right, k, cnt, ans);
    }
};
```

---

## Example

Consider `kthSmallest(root, 3)` on:

```text
      5
     / \
    3   8
   / \
  2   4
```

```text
inorder visit order: 2, 3, 4, 5, 8
cnt=1 at 2, cnt=2 at 3, cnt=3 at 4 -> matches k=3 -> ans=4, stop
```

`kthSmallest(root, 3)` returns **4**.

---

## Complexity

- **Time:** `O(h + k)` — in the worst case `O(n)`, but the traversal stops as soon as the k-th node is found, so it doesn't necessarily visit the whole tree.
- **Space:** `O(h)` recursion stack.

---

## Pattern to Remember

```text
solve(node, k, &cnt, &ans):
  node == null: return
  solve(node.left, k, cnt, ans)
  cnt++
  if cnt == k: ans = node.data; return
  solve(node.right, k, cnt, ans)
```

### Key Idea

> **"k-th smallest in a BST" is just "the k-th node visited by an inorder traversal" — the BST's own structure keeps values in sorted order for free, turning what would otherwise require sorting into a simple counted traversal.**
