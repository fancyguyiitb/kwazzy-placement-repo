# Check if a Binary Tree is Height-Balanced

## Problem

Given the root of a binary tree, check whether it is **height-balanced** — for every node in the tree, the heights of its left and right subtrees differ by at most `1`.

Examples:

```text
      1                    1
     / \                  /
    2   3                2
   /                    /
  4                    3
→ balanced (true)     /
                      4
                    → NOT balanced (false, height diff at root = 3)
```

Builds on the same idea as [diameter of tree](../diameter%20of%20tree/readme.md) — avoid recomputing height separately at every node.

---

## Intuition

Checking "is this node balanced" needs the heights of its subtrees — and checking balance at *every* node (as the definition requires) means height is needed everywhere. Computing height with a separate function call at each node costs `O(n)` per node, `O(n^2)` overall. The fix, same as the diameter problem: compute **balance and height together** in one post-order pass — each call returns both.

---

## Approach

**`solve(root)`** returns `{is this subtree balanced, height of this subtree}`:

1. Base case: `root == nullptr` → `{true, 0}` (an empty tree is trivially balanced).
2. Base case: `root` is a leaf → `{true, 1}`.
3. Recursively get `left = solve(root->left)`, `right = solve(root->right)`.
4. This subtree is balanced only if **both** children's subtrees are themselves balanced **and** their heights differ by at most `1`: `left.first && right.first && abs(left.second - right.second) <= 1`.
5. `height = 1 + max(left.second, right.second)`.
6. Return `{ans, height}`.

**`isBalanced(root)`** just returns `solve(root).first`.

---

## Code

```cpp
class Solution {
  public:
    // A tree is height-balanced if, for EVERY node, the heights of its left and right subtrees
    // differ by at most 1. Checking this naively (separate height() calls per node) is O(n^2) —
    // instead, balance and height are computed together in one O(n) post-order pass, same pattern
    // as "diameter of tree".
    bool isBalanced(Node* root) {
        return solve(root).first;
    }
    
    // solve(root) returns {is this subtree balanced, height of this subtree}.
    pair<bool, int> solve(Node* root) {
        //null case
        if(!root)
            return {true, 0};
        //leaf node/singular node
        if(!root->left && !root->right)
            return {true, 1};
        
        //recursive calls
        auto left = solve(root->left);
        auto right = solve(root->right);
        
        // this subtree is balanced only if BOTH children's subtrees are themselves balanced AND
        // their heights differ by at most 1 at this node
        bool ans = left.first && right.first && abs(left.second - right.second) <= 1;
        int height = 1 + max(left.second, right.second);
        
        return {ans, height};
    }
};
```

---

## Example

Consider the unbalanced tree:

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
solve(4): leaf -> {true, 1}
solve(3): left=solve(4)={true,1}, right=solve(null)={true,0}
          ans = true && true && |1-0|<=1 = true
          height = 1+max(1,0) = 2 -> {true, 2}
solve(2): left=solve(3)={true,2}, right={true,0}
          ans = true && true && |2-0|<=1 = false   <- diff is 2, exceeds 1
          height = 1+max(2,0) = 3 -> {false, 3}
solve(1): left=solve(2)={false,3}, right={true,0}
          ans = false && ... = false (left.first already false, short-circuits)
          height = 1+max(3,0) = 4 -> {false, 4}
```

`isBalanced(root)` returns **false** — correctly caught at node `2`, where the left subtree (height 2, via node 3->4) and right subtree (height 0, empty) differ by more than 1.

---

## Complexity

- **Time:** `O(n)` — single post-order pass, each node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node):
  node == null: {true, 0}
  node is leaf: {true, 1}
  left = solve(node.left); right = solve(node.right)
  isBalanced = left.isBalanced && right.isBalanced && abs(left.height - right.height) <= 1
  height = 1 + max(left.height, right.height)
  return {isBalanced, height}
```

### Key Idea

> **Any "check this property at every node, where the property depends on subtree height" problem (balance, diameter, sum-tree validity) falls into the same O(n^2)-trap-avoidance pattern: bundle the height computation into the same post-order pass as the check itself, since height is needed at every node regardless.**
