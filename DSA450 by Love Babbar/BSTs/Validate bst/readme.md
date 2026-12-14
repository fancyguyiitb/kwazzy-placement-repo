# Validate a Binary Search Tree

## Problem

Given the root of a binary tree, determine whether it is a valid BST (every node's value is strictly within the open range implied by all of its ancestors — not just its immediate parent).

Example:

```text
      5                    5
     / \                  / \
    3   8                3   8
   / \                      /
  1   4                    4
→ valid BST                → NOT valid (4 < 5, but it's in the right subtree, so it must be > 5)
```

---

## Intuition

Checking only `node.left.data < node.data < node.right.data` at each node isn't enough — a node could satisfy that locally while still violating the constraint imposed by a grandparent or higher ancestor (like the `4` in the second example above, which is less than its immediate parent `8` but is still invalid because it's less than the root `5` while sitting in the root's *right* subtree). The fix: thread a `[minVal, maxVal]` range down through the recursion, narrowing at every step — a left move caps the upper bound at the parent's value minus one, a right move raises the lower bound to the parent's value plus one. This way every node is checked against the *full* set of constraints inherited from every ancestor, not just its direct parent.

---

## Approach

**`solve(root, minVal, maxVal)`**:

1. Base case: `root == nullptr` → `true` (an empty subtree is trivially valid).
2. If `root->data` falls outside `[minVal, maxVal]` → `false`.
3. Recurse: `left = solve(root->left, minVal, root->data - 1)`, `right = solve(root->right, root->data + 1, maxVal)`.
4. Return `left && right`.

**`isBST(root)`** kicks off `solve(root, LLONG_MIN, LLONG_MAX)` — the widest possible initial range.

---

## Bugs found and fixed

1. **Missing semicolon after the class definition** — the file ended with `}` instead of `};`, a compile error (`expected ';' after class definition`).

2. **Integer overflow on `INT_MIN`/`INT_MAX` values:** `minVal`/`maxVal` were plain `int`, and `root->data - 1` / `root->data + 1` silently overflow when `root->data` is `INT_MIN` or `INT_MAX` respectively — wrapping around to the *opposite* end of the `int` range.

   **Confirmed via a compiled test:** a tree with a node holding `INT_MAX` that has *any* right child should always be invalid — no `int` can exceed `INT_MAX`, so no legal value could ever occupy that position. But the buggy code computed `root->data + 1` as the new lower bound for the right subtree, which overflows `INT_MAX + 1` around to `INT_MIN` — meaning *any* value (even `INT_MIN` itself) would pass the `>= minVal` check, so the invalid tree was incorrectly validated as `true`.

   **Fix:** widened `minVal`/`maxVal` (and the initial call's bounds) to `long long`, and cast `root->data` to `long long` before the `±1` arithmetic, so the computation never overflows regardless of `root->data`'s value.

**Re-verified** after both fixes: the `INT_MAX`-with-right-child case now correctly returns `false`, single-node trees holding `INT_MIN`/`INT_MAX` alone still correctly return `true`, and both a normal valid BST and a manually-corrupted one still validate correctly.

---

## Code

```cpp
class Solution {
  public:
    // BUG FIX: `minVal`/`maxVal` were `int`, and `root->data - 1` / `root->data + 1` overflow
    // when `root->data` is INT_MIN or INT_MAX respectively, wrapping around to the opposite end
    // of the int range. Confirmed via a compiled test: a node with value INT_MAX that has ANY
    // right child should always be invalid (no int can exceed INT_MAX), but the overflowed bound
    // (INT_MAX + 1 wraps to INT_MIN) made the check pass trivially, incorrectly reporting such a
    // tree as a valid BST. Fixed by widening the bounds to `long long`, so `root->data ± 1` never
    // overflows regardless of `root->data`'s value.
    bool isBST(Node* root) {
        // code here
        return solve(root, LLONG_MIN, LLONG_MAX);
    }

    bool solve(Node* root, long long minVal, long long maxVal) {
        if(!root)
            return true;

        if(root->data < minVal || root->data > maxVal)
            return false;

        bool left = solve(root->left, minVal, (long long)root->data - 1);
        bool right = solve(root->right, (long long)root->data + 1, maxVal);

        return left && right;
    }
};
```

---

## Example

Consider the invalid tree:

```text
      5
     / \
    3   8
       /
      4
```

```text
solve(5, LLONG_MIN, LLONG_MAX): 5 in range -> recurse
  solve(3, LLONG_MIN, 4): 3 in range -> leaf-ish, both children null -> true
  solve(8, 6, LLONG_MAX): 8 in range -> recurse
    solve(4, 6, LLONG_MAX): 4 < 6 (minVal) -> FALSE
    solve(null, ...): true
    -> left=false, right=true -> false
  -> left=true, right=false -> false
```

`isBST(root)` returns **false** — correctly catching that `4`, despite being less than its immediate parent `8`, violates the constraint inherited from the root (`5`): everything in the root's right subtree must be `> 5`.

---

## Complexity

- **Time:** `O(n)` — every node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node, minVal, maxVal):
  node == null: true
  node.data < minVal or node.data > maxVal: false
  left = solve(node.left, minVal, node.data - 1)
  right = solve(node.right, node.data + 1, maxVal)
  return left and right
```

### Key Idea

> **Validating a BST requires checking each node against the FULL range inherited from every ancestor, not just its immediate parent — and whenever that range's bounds are computed via `node.data ± 1`, use a wider type than the node's own value type, or a node holding the type's exact minimum/maximum value will silently overflow the bound into passing a check it should fail.**
