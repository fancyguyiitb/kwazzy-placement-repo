# Largest Subtree Sum in a Binary Tree

## Problem

Given the root of a binary tree, find the maximum sum achievable by any of its subtrees (the sum of all node values within that subtree).

Example:

```text
      1
     / \
   -2    3
   / \
  4   5
→ max subtree sum = 11   (subtree rooted at -2: -2+4+5 = 7; subtree rooted at 1: 1+7+3=11 — the whole tree wins here)
```

---

## Intuition

Checking every subtree's sum independently (a separate `O(n)` sum calculation per node) costs `O(n^2)` overall. Since every node's subtree sum is needed anyway to compute its *parent's* subtree sum, a single post-order pass can compute every subtree's sum exactly once, tracking the best one seen so far along the way.

---

## Approach

**`solve(root, sum, maxSum)`** returns the sum of the subtree rooted at `root`, updating `maxSum` as a side effect:

1. Base case: `root == nullptr` → `0`.
2. Recursively get `leftAns = solve(root->left, ...)` and `rightAns = solve(root->right, ...)` — each is that subtree's total sum.
3. `sum = root->data + leftAns + rightAns` — this subtree's total.
4. `maxSum = max(maxSum, sum)` — update the running best.
5. Return `sum`.

**`maxSubtreeSum(root)`** initializes `maxSum = INT_MIN` (so even a tree of entirely negative values reports its actual best subtree sum, not `0`) and kicks off `solve`.

---

## Code

```cpp
class Solution {
  public:
    // Post-order pass: each subtree's total sum is needed anyway (to report up to its parent), so
    // computing "sum of this subtree" and "best sum seen so far" together in one O(n) pass avoids
    // the O(n^2) trap of a separate sum() call at every node.
    int maxSubtreeSum(Node* root) {
        int sum = 0;
        int maxSum = INT_MIN;
        solve(root, sum, maxSum);
        return maxSum;
    }

    // Returns the sum of the subtree rooted at `root` (and updates maxSum as a side effect).
    // Note: the `sum` reference parameter is only ever written, never read — solve's own return
    // value already carries the subtree sum back to the caller, so `sum` is effectively redundant
    // (harmless, just unused output).
    int solve(Node* root, int &sum, int &maxSum) {
        if(!root)
            return 0;

        int leftAns = solve(root->left, sum, maxSum);
        int rightAns = solve(root->right, sum, maxSum);

        sum = root->data + leftAns + rightAns;
        maxSum = max(maxSum, sum);

        return sum;
    }
};
```

---

## Example

Consider:

```text
      1
     / \
   -2    3
   / \
  4   5
```

```text
solve(4): leaf -> sum=4, maxSum=max(-inf,4)=4 -> returns 4
solve(5): leaf -> sum=5, maxSum=max(4,5)=5 -> returns 5

solve(-2): leftAns=4, rightAns=5
           sum = -2+4+5 = 7, maxSum=max(5,7)=7 -> returns 7

solve(3): leaf -> sum=3, maxSum=max(7,3)=7 -> returns 3

solve(1): leftAns=7, rightAns=3
          sum = 1+7+3 = 11, maxSum=max(7,11)=11 -> returns 11
```

`maxSubtreeSum(root)` returns **11**.

---

## Complexity

- **Time:** `O(n)` — single post-order pass, each node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node, &maxSum):
  node == null: 0
  left = solve(node.left, maxSum); right = solve(node.right, maxSum)
  sum = node.data + left + right
  maxSum = max(maxSum, sum)
  return sum
```

### Key Idea

> **Whenever a problem needs an aggregate ("subtree sum") checked at every single node, compute it in the same post-order pass that reports it up to the parent — never spin up a fresh O(n) helper call per node, since that's exactly the O(n) -> O(n^2) trap this pattern (shared with diameter, balance-checking, and sum-tree validation) exists to avoid.**
