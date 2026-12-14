# Kth Ancestor in a Binary Tree

## Problem

Given the root of a binary tree, a value `k`, and a node value `node`, find the value of the ancestor that is `k` levels above `node`. Return `-1` if `node` doesn't exist in the tree, or if it doesn't have `k` ancestors.

Example:

```text
        1
       /
      2
     /
    3
   /
  4
→ kthAncestor(root, k=2, node=4) = 2   (ancestors of 4: 3 is 1st, 2 is 2nd)
→ kthAncestor(root, k=5, node=4) = -1  (only 3 ancestors exist)
```

---

## Intuition

A single post-order search can both *find* the target node and *count levels back up to the root* in one pass: search down for `node`; once found, the recursion naturally unwinds one call frame per level as it climbs back toward the root. Decrementing a shared counter `k` once per level climbed means `k` hits `0` exactly `k` levels above the target — at which point the current `root` of that call frame is the answer.

---

## Approach

**`solve(root, k, node)`** returns the found node (propagated upward) using a `k` passed **by reference** so every level shares the same running countdown:

1. Base case: `root == nullptr` → `nullptr` (not found down this path).
2. If `root->data == node`, return `root` directly — this is the target itself, `0` levels climbed so far.
3. Recurse into the left subtree. If it returned non-null (target found somewhere on the left):
   - Decrement `k` (one more level climbed).
   - If `k == 0`, the **current** `root` is exactly `k` levels above the target — return it.
   - Otherwise, keep passing the found node up unchanged.
4. Only if the left subtree didn't contain the target, repeat the same check for the right subtree.
5. If neither side found it, return `nullptr`.

**`kthAncestor(root, k, node)`** calls `solve`, then checks: if the result is null, or `k` is still `> 0` (meaning the recursion ran out of tree before counting down to `0`), return `-1`; otherwise return the found ancestor's value.

---

## Code

```cpp
class Solution {
  public:
    // Find the ancestor that is k levels above the node with value `node`.
    int kthAncestor(Node *root, int k, int node) {
        Node* ans = solve(root, k, node);

        if(!ans || k > 0) //if ans is nullptr or k is still greater than 0, it means we didn't find the kth ancestor
            return -1;

        return ans->data;
    }
    
    // Post-order search: find `node` first (k untouched at that point, since we're AT it, 0 levels
    // up). Then, as the recursion unwinds back up the call stack toward the root, decrement k once
    // per level climbed. The moment k hits 0, the current `root` IS the kth ancestor — return it
    // and stop decrementing further (further unwinding just passes that same answer straight up
    // unchanged). `k` is passed by reference so every level shares the same running countdown.
    Node* solve(Node* root, int &k, int node) {
        if(!root)
            return nullptr;

        if(root->data == node)
            return root; // found the target itself: 0 ancestors climbed so far

        Node* left = solve(root->left, k, node);

        if(left) {
            --k; // climbed one more level toward the root

            if(k == 0)
                return root; // this level IS the kth ancestor

            return left; // keep propagating the already-found answer upward
        }

        // only check the right subtree if the target wasn't found on the left
        Node* right = solve(root->right, k, node);

        if(right) {
            --k;

            if(k == 0)
                return root;

            return right;
        }

        return nullptr; // target not found in this subtree at all
    }
};
```

---

## Example

Consider `kthAncestor(root, k=2, node=4)` on the left-skewed chain:

```text
    1
   /
  2
 /
3
/
4
```

```text
solve(1, k=2, 4):
  solve(2, k=2, 4):
    solve(3, k=2, 4):
      solve(4, k=2, 4): 4==4 -> return node4   (found; k untouched, still 2)
    left = node4 (non-null) -> --k => k=1; k!=0 -> return node4
  left = node4 (non-null, from the call above) -> --k => k=0; k==0 -> return node2 (THIS level)
left (back in solve(1,...)) = node2 (non-null) -> --k => k=-1; k!=0 -> return node2
```

`kthAncestor` returns `ans=node2`, `k=-1` → condition `!ans || k>0` is false → returns **`2`**.

---

## Complexity

- **Time:** `O(n)` — single post-order traversal in the worst case.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node, &k, target):
  node == null: null
  node.data == target: return node          (found it; k untouched)
  left = solve(node.left, k, target)
  if left: --k; return (k==0) ? node : left
  right = solve(node.right, k, target)
  if right: --k; return (k==0) ? node : right
  return null
```

### Key Idea

> **Finding "the node k levels above X" is naturally a post-order problem: the recursion call stack IS the path from X back to the root, so unwinding it while decrementing a shared counter turns "count k levels up" into "stop unwinding at the right depth" — no separate parent-pointer map or explicit path array needed.**
