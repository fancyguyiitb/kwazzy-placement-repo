# Construct a Binary Tree from Inorder and Preorder Traversals

## Problem

Given the inorder and preorder traversal sequences of a binary tree (with no duplicate values), reconstruct the original tree.

Example:

```text
inorder  = [9, 3, 15, 20, 7]
preorder = [3, 9, 20, 15, 7]
→
      3
     / \
    9  20
      /  \
     15   7
```

Cross-references [bt from inorder and postorder](../bt%20from%20inorder%20and%20postorder/readme.md) — same core idea, mirrored for the other traversal order.

---

## Intuition

**Preorder** always lists a subtree's root *before* its children: `[ROOT, left subtree, right subtree]`. So scanning preorder left to right naturally visits nodes in exactly root-then-children order. **Inorder** lists `[left subtree, ROOT, right subtree]` — so once a node's value is located within the *current inorder range*, everything to its left in that range is its left subtree, and everything to its right is its right subtree. Combining both: preorder tells you *what* the next root is; inorder tells you *where its subtrees' boundaries are*.

---

## Approach

**`solve(idx, in, pre, start, end)`** builds the subtree whose inorder values fall within `in[start..end]`, using `idx` (shared across the whole recursion, passed by reference) to track the next unused preorder position:

1. Base case: `idx` out of bounds, or `start > end` (empty range) → `nullptr`.
2. `el = pre[idx++]` — the next preorder value is always the root of the current subtree.
3. Create `root` with that value.
4. Find `elIndex`, `el`'s position within `in` — this splits the current inorder range into `[start, elIndex-1]` (left subtree) and `[elIndex+1, end]` (right subtree).
5. Recurse: `root->left = solve(idx, in, pre, start, elIndex-1)`, then `root->right = solve(idx, in, pre, elIndex+1, end)` — **left before right**, matching preorder's natural scan order.
6. Return `root`.

**`buildTree(inorder, preorder)`** kicks off `solve` with `idx = 0` and the full inorder range.

---

## Code

```cpp
class Solution {
  public:
    // Preorder is [ROOT, left subtree, right subtree] — so scanning preorder forward gives nodes
    // in exactly ROOT, left, right order already. `idx` walks forward through preorder, always
    // pointing at "the next node to be built" (always a root, of some subtree).
    Node *buildTree(vector<int> &inorder, vector<int> &preorder) {
        int idx = 0;
        return solve(idx, inorder, preorder, 0, inorder.size() - 1);
    }
    
    Node* solve(int &idx, vector<int> &in, vector<int> &pre, int start, int end) {
        if(idx >= in.size() || start > end)
            return nullptr;
        
        int el = pre[idx++]; // the current root (preorder lists root before its subtrees)
        Node* root = new Node(el);
        // el's position in inorder splits [start, elIndex-1] = left subtree, [elIndex+1, end] = right subtree
        int elIndex = find(in.begin(), in.end(), el) - in.begin();
        
        // LEFT built before RIGHT here, matching preorder's natural scan order (root, left,
        // right) — unlike the postorder variant, no order-reversal trick is needed
        root->left = solve(idx, in, pre, start, elIndex - 1);
        root->right = solve(idx, in, pre, elIndex + 1, end);
        
        return root;
    }

};
```

---

## Example

Consider `inorder = [9, 3, 15, 20, 7]`, `preorder = [3, 9, 20, 15, 7]`:

```text
solve(idx=0, range=[0,4]): el=pre[0]=3, idx=1; root=Node(3)
  elIndex of 3 in inorder = 1 -> left range=[0,0], right range=[2,4]

  solve(idx=1, range=[0,0]): el=pre[1]=9, idx=2; root=Node(9)
    elIndex of 9 = 0 -> left range=[0,-1] (empty), right range=[1,0] (empty)
    solve(range=[0,-1]): empty -> null
    solve(range=[1,0]): empty -> null
    returns Node(9), no children

  solve(idx=2, range=[2,4]): el=pre[2]=20, idx=3; root=Node(20)
    elIndex of 20 = 3 -> left range=[2,2], right range=[4,4]

    solve(idx=3, range=[2,2]): el=pre[3]=15, idx=4; root=Node(15)
      elIndex of 15 = 2 -> left=[2,1] empty, right=[3,2] empty -> leaf
      returns Node(15)

    solve(idx=4, range=[4,4]): el=pre[4]=7, idx=5; root=Node(7)
      elIndex of 7 = 4 -> left=[4,3] empty, right=[5,4] empty -> leaf
      returns Node(7)

    returns Node(20) with left=15, right=7

  returns Node(3) with left=9, right=20
```

Result matches the diagram above.

---

## Complexity

- **Time:** `O(n^2)` as written — `find()` does a linear scan of `in` for every node. (Pre-computing a value-to-index hashmap once, outside the recursion, would bring this down to `O(n)`.)
- **Space:** `O(n)` for the tree nodes, `O(h)` recursion stack.

---

## Pattern to Remember

```text
solve(&idx, in, pre, start, end):
  if idx out of bounds or start > end: return null
  el = pre[idx++]              (preorder: root comes first)
  root = Node(el)
  elIndex = position of el in in[start..end]
  root.left  = solve(idx, in, pre, start, elIndex-1)
  root.right = solve(idx, in, pre, elIndex+1, end)
  return root
```

### Key Idea

> **Preorder tells you WHAT the next root is (just read it off in order); inorder tells you WHERE that root's subtrees begin and end (split around its position). Any two traversal orders that between them pin down both "identity" and "boundaries" are enough to reconstruct a tree uniquely — which is also why inorder alone, or preorder+postorder alone, is NOT enough.**
