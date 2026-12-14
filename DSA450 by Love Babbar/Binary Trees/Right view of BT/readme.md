# Right View of a Binary Tree

## Problem

Given the root of a binary tree, return the values visible when looking at the tree from the **right side** — the rightmost node at each level, top to bottom.

Example:

```text
        1
       / \
      2   3
       \
        4
→ right view = [1, 3, 4]
```

Cross-references [Left view of BT](../Left%20view%20of%20BT/readme.md) — identical technique, mirrored.

---

## Intuition

Mirror image of the left-view approach: a pre-order DFS that always visits **right before left** reaches the rightmost node of each level *first*. Tracking "has this level already been recorded?" and only recording the first arrival at each level then produces the right view.

---

## Approach

**`solve(root, ans, level)`**, pre-order:

1. Base case: `root == nullptr` → return.
2. If `ans.size() == level`, this is the first time this level has been reached — record `root->data`.
3. Recurse **right** first (`level + 1`), then left (`level + 1`) — visiting right before left guarantees the rightmost node at each level is always the first to trigger the `ans.size() == level` condition.

**`rightView(root)`** just kicks off `solve(root, ans, 0)`.

---

## Code

```cpp
class Solution {
    public:
        // Mirror of "Left view of BT": pre-order DFS visiting RIGHT before left, so the first node
        // reached at each level is the rightmost node at that level.
        vector<int> rightView(Node* root) {
            vector<int> ans;
            solve(root, ans, 0);
            return ans;
        }

        void solve(Node* root, vector<int> &ans, int level) {
            if(!root)
                return;

            if(ans.size() == level) // first time visiting this level
                ans.push_back(root->data);
            solve(root->right, ans, level + 1);
            solve(root->left, ans, level + 1);
            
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
  solve(3, ans=[1], level=1): ans.size()=1==level -> push 3 -> ans=[1,3]
    solve(null, level=2): return    (3 has no right child)
    solve(null, level=2): return    (3 has no left child)
  solve(2, ans=[1,3], level=1): ans.size()=2 != level(1) -> skip (level 1 already recorded, by node 3)
    solve(4, ans=[1,3], level=2): ans.size()=2==level -> push 4 -> ans=[1,3,4]
      solve(null, level=3): return
      solve(null, level=3): return
    solve(null, level=2): return    (2 has no left child)
```

`rightView(root)` returns **`[1, 3, 4]`**.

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
  solve(node.right, ans, level+1)             (RIGHT first)
  solve(node.left, ans, level+1)
```

### Key Idea

> **Left view and right view are the same algorithm with the two recursive calls' order swapped — whichever side is recursed into first is the side that always wins the "first to reach this level" race, since DFS fully explores one subtree before even starting the other.**
