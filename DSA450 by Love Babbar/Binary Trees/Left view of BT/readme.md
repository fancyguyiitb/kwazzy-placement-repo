# Left View of a Binary Tree

## Problem

Given the root of a binary tree, return the values visible when looking at the tree from the **left side** — the leftmost node at each level, top to bottom.

Example:

```text
        1
       / \
      2   3
       \
        4
→ left view = [1, 2, 4]
```

Cross-references [Right view of BT](../Right%20view%20of%20BT/readme.md) — identical technique, mirrored.

---

## Intuition

A pre-order DFS that always visits **left before right** reaches the leftmost node of each level *first*, before any other node at that same level (whether deeper in the left subtree, or anywhere in the right subtree). So tracking "has this level already been recorded?" and only recording the first arrival at each level produces exactly the left view — no need to compare node positions explicitly or do a level-order BFS.

---

## Approach

**`solve(root, ans, level)`**, pre-order:

1. Base case: `root == nullptr` → return.
2. If `ans.size() == level`, this is the **first** time this level has been reached (since `ans` is filled level-by-level in order as DFS reaches each level for the first time) — record `root->data`.
3. Recurse left first (`level + 1`), then right (`level + 1`) — visiting left before right is what guarantees the leftmost node at each level is always the first to trigger the `ans.size() == level` condition.

**`leftView(root)`** just kicks off `solve(root, ans, 0)`.

---

## Code

```cpp
class Solution {
    public:
        // Pre-order DFS, visiting LEFT before right. At each level, the FIRST node this reaches is
        // the leftmost node at that level, so `ans.size() == level` (meaning this level hasn't
        // been recorded yet) catches exactly that first arrival. Any later arrival at the same
        // level (from deeper in the left subtree, or from the right subtree) is skipped since
        // ans.size() has already grown past that level's index.
        vector<int> leftView(Node* root) {
            vector<int> ans;
            solve(root, ans, 0);
            return ans;
        }

        void solve(Node* root, vector<int> &ans, int level) {
            if(!root)
                return;

            if(ans.size() == level) // first time visiting this level
                ans.push_back(root->data);
            solve(root->left, ans, level + 1);
            solve(root->right, ans, level + 1);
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
       \
        4
```

```text
solve(1, ans=[], level=0): ans.size()=0==level -> push 1 -> ans=[1]
  solve(2, ans=[1], level=1): ans.size()=1==level -> push 2 -> ans=[1,2]
    solve(null, level=2): return   (2 has no left child)
    solve(4, ans=[1,2], level=2): ans.size()=2==level -> push 4 -> ans=[1,2,4]
      solve(null, level=3): return
      solve(null, level=3): return
  solve(3, ans=[1,2,4], level=1): ans.size()=3 != level(1) -> skip (level 1 already recorded, by node 2)
    solve(null, level=2): return
    solve(null, level=2): return
```

`leftView(root)` returns **`[1, 2, 4]`**.

---

## Complexity

- **Time:** `O(n)` — every node visited exactly once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node, ans, level):
  node == null: return
  ans.size() == level: ans.push(node.data)   (first arrival at this level)
  solve(node.left, ans, level+1)              (LEFT first)
  solve(node.right, ans, level+1)
```

### Key Idea

> **"First node to reach a level in a left-first DFS" is a cheap, index-free way to compute the left view — the `ans.size() == level` check works because `ans` fills up strictly level-by-level as DFS first touches each depth, with left-before-right recursion guaranteeing that first touch is always the leftmost node.**
