# Check if a Binary Tree is a Sum Tree

## Problem

Given a binary tree, check whether it is a **sum tree** — a tree where every non-leaf node's value equals the sum of all values in its left and right subtrees. Leaf nodes (and the empty tree) trivially count as sum trees.

Examples:

```text
      26
     /   \
    10    3
   /  \    \
  4   6    3
→ true   (10 == 4+6, 3 == 0+3, 26 == 20+6)

      26
     /   \
    10    3
   /  \    \
  4   5    3
→ false  (10 != 4+5)
```

This is the "verify" counterpart to [Convert Binary Tree to Sum Tree](../Covert%20binary%20tree%20to%20sum%20tree/readme.md) — same underlying idea (a node's value vs. the sum of its subtrees), but checking instead of converting.

---

## Intuition

Checking "is `root` a sum node" requires knowing the **total sum** of both of its subtrees — not just whether they are themselves sum trees. If sum-tree validity and subtree sum were computed as two separate functions, computing the sum freshly at every node would cost `O(n)` per node, giving `O(n^2)` overall (the same trap as the naive diameter approach). Since the sum is needed at every single node anyway, the fix is to compute **both together** in one post-order pass: each recursive call returns `{is this subtree a sum tree, total sum of this subtree}`.

---

## Approach

**`solve(root)`** returns `{isSumTree, totalSum}` for the subtree rooted at `root`:

1. Base case: `root == nullptr` → `{true, 0}` — an empty tree is a (trivial) sum tree with sum `0`.
2. Base case: `root` is a leaf → `{true, root->data}` — a leaf is a (trivial) sum tree, and its total sum is just its own value.
3. Recursively get `leftAns = solve(root->left)` and `rightAns = solve(root->right)`.
4. `root` is a valid sum node only if **both** conditions hold:
   - `root->data == leftAns.second + rightAns.second` (its value matches the combined subtree sum), **and**
   - `leftAns.first && rightAns.first` (both subtrees are themselves valid sum trees — a correct total with an invalid subtree underneath still doesn't count).
5. `sum = root->data + leftAns.second + rightAns.second` — the total sum of this whole subtree, passed up to the parent.
6. Return `{ans, sum}`.

**`isSumTree(root)`** just returns `solve(root).first`.

---

## Code

```cpp
class Solution {
  public:
    // A "sum tree" is a tree where every non-leaf node's value equals the sum of the values in
    // its left and right subtrees. Every leaf (and the empty tree) trivially counts as a sum tree.
    bool isSumTree(Node* node) {
        return solve(node).first;
    }

    // solve(root) returns {is this subtree a sum tree, total sum of values in this subtree}.
    // Checking "is a sum tree" needs each subtree's TOTAL SUM anyway (to compare against the
    // parent's value), so both are computed together in a single O(n) post-order pass instead of
    // calling a separate sum() helper at every node (which would be O(n^2)).
    pair<bool, int> solve(Node* root) {
        if(!root)   
            return {true, 0}; // An empty tree is a sum tree with sum 0

        if(!root->left && !root->right)
            return {true, root->data}; // A leaf node is a sum tree with sum equal to its value

        auto leftAns = solve(root->left);
        auto rightAns = solve(root->right);

        // root is a valid sum node only if its value equals the combined sum of both subtrees
        // AND both subtrees are themselves valid sum trees (a wrong leftAns/rightAns.first poisons
        // the whole subtree even if the totals happen to add up)
        bool ans = root->data == leftAns.second + rightAns.second && leftAns.first && rightAns.first;
        int sum = root->data + leftAns.second + rightAns.second; // Total sum of the subtree rooted at this node

        return {ans, sum};
    }
};
```

---

## Example

Consider the `true` case:

```text
      26
     /   \
    10    3
   /  \    \
  4   6    3
```

```text
solve(4): leaf -> {true, 4}
solve(6): leaf -> {true, 6}
solve(10): leftAns={true,4}, rightAns={true,6}
           ans = (10 == 4+6) && true && true = true
           sum = 10+4+6 = 20 -> returns {true, 20}

solve(3 leaf, bottom-right): leaf -> {true, 3}
solve(3, root's right child): leftAns=solve(null)={true,0}, rightAns={true,3}
           ans = (3 == 0+3) && true && true = true
           sum = 3+0+3 = 6 -> returns {true, 6}

solve(26): leftAns=solve(10)={true,20}, rightAns=solve(3)={true,6}
           ans = (26 == 20+6) && true && true = true
           sum = 26+20+6 = 52 -> returns {true, 52}
```

`isSumTree(root)` returns **true**.

Now the `false` case (`4,5` instead of `4,6`):

```text
solve(10): leftAns={true,4}, rightAns={true,5}
           ans = (10 == 4+5) = (10 == 9) = false   <- mismatch here
           sum = 10+4+5 = 19 -> returns {false, 19}

solve(26): leftAns=solve(10)={false,19}, rightAns=solve(3)={true,6}
           ans = (26 == 19+6) && false && true = false
```

`isSumTree(root)` returns **false** — even though `26 == 19+6 == 25`... wait, `19+6=25 != 26`, so the top-level sum check also fails independently; either way `leftAns.first == false` alone is enough to force the result to `false`.

---

## Complexity

- **Time:** `O(n)` — single post-order pass, every node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node):
  node == null: {true, 0}
  node is leaf: {true, node.data}
  left = solve(node.left); right = solve(node.right)
  isValid = (node.data == left.sum + right.sum) && left.isValid && right.isValid
  sum = node.data + left.sum + right.sum
  return {isValid, sum}
```

### Key Idea

> **Whenever validating a node's property against its subtrees requires an aggregate (like a sum) that must also be reported up to the parent, compute the validity check and the aggregate together in one pass — splitting them into separate functions turns an `O(n)` traversal into an `O(n^2)` one, since the aggregate would otherwise be recomputed from scratch at every node.**
