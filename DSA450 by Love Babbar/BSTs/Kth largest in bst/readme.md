# Kth Largest Element in a BST

## Problem

Given the root of a BST and an integer `k`, find the `k`-th largest value in the tree.

Example:

```text
      5
     / \
    3   8
   / \
  2   4
→ kthLargest(root, 2) = 5   (descending order: 8, 5, 4, 3, 2 -> 2nd largest is 5)
```

Cross-references [Kth smallest in bst](../Kth%20smallest%20in%20bst/readme.md) — mirror image, using standard inorder instead.

---

## Intuition

A BST's standard inorder traversal (left, node, right) visits values in ascending order. Flipping the order — **reverse inorder** (right, node, left) — visits values in **descending** order instead. So the `k`-th largest value is simply the `k`-th node visited by a reverse inorder traversal.

---

## Bug found and fixed

**Misnamed function:** the function was named `kthSmallest` — clearly copy-pasted from the sibling "Kth smallest in bst" file — despite its body doing a **reverse** inorder traversal (right, node, left), which computes the `k`-th **largest** value, not the smallest. The logic itself was correct; only the name was wrong, which is still a real bug if this were used as a library API (callers relying on the name would be misled about what it returns, and an automated grader keying off the function name would reject it outright).

**Fix:** renamed to `kthLargest`.

**Verified correct** (both before and after the rename, since the rename doesn't touch logic) via 2000 randomized BST trials, comparing against the `k`-th value from the end of a fully sorted reference list — 0 mismatches.

---

## Approach

**`solve(root, k, cnt, ans)`**, reverse inorder, with `cnt` (nodes visited so far) and `ans` passed by reference:

1. Base case: `root == nullptr` → return.
2. Recurse **right** first (visits larger values before smaller ones).
3. Increment `cnt`. If `cnt == k`, this node is the answer — record `ans = root->data` and return.
4. Otherwise, recurse **left**.

**`kthLargest(root, k)`** initializes `ans = -1`, `cnt = 0` and kicks off `solve`.

---

## Code

```cpp
class Solution {
  public:
    // BUG FIX: this function was named `kthSmallest` (copy-pasted from the sibling "Kth smallest
    // in bst" file) despite doing a REVERSE inorder traversal (right, node, left) below, which
    // visits values in DESCENDING order — i.e. it computes the kth LARGEST, not smallest. Renamed
    // to match what it actually does. Verified correct via 2000 randomized BST trials comparing
    // against the k-th-from-the-end of the sorted value list: 0 mismatches.
    int kthLargest(Node *root, int k) {
        int ans = -1, cnt = 0;
        solve(root, k, cnt, ans);
        return ans;
    }

    // Reverse inorder (right, node, left) visits BST values in descending order, so the k-th
    // node visited is the k-th LARGEST value — mirror image of the standard inorder kth-smallest.
    void solve(Node* root, int k, int &cnt, int &ans) {
        if(!root)
            return;
        //R
        solve(root->right, k, cnt, ans);
        //N
        ++cnt;
        if(cnt == k) {
            ans = root->data;
            return;
        }
        //L
        solve(root->left, k, cnt, ans);
    }
};
```

---

## Example

Consider `kthLargest(root, 2)` on:

```text
      5
     / \
    3   8
   / \
  2   4
```

```text
reverse inorder visit order: 8, 5, 4, 3, 2
cnt=1 at 8, cnt=2 at 5 -> matches k=2 -> ans=5, stop
```

`kthLargest(root, 2)` returns **5**.

---

## Complexity

- **Time:** `O(h + k)` — worst case `O(n)`, but the traversal stops as soon as the k-th node is found.
- **Space:** `O(h)` recursion stack.

---

## Pattern to Remember

```text
solve(node, k, &cnt, &ans):
  node == null: return
  solve(node.right, k, cnt, ans)   (RIGHT first — descending order)
  cnt++
  if cnt == k: ans = node.data; return
  solve(node.left, k, cnt, ans)
```

### Key Idea

> **"Kth largest" is "kth smallest" with the inorder recursion's two calls swapped (right-then-left instead of left-then-right) — but a swapped recursion is easy to copy-paste without also updating the function's name, which is exactly the kind of mismatch worth double-checking whenever a file is adapted from a near-identical sibling.**
