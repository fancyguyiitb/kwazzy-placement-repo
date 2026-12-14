# Construct a Binary Tree from Inorder and Postorder Traversals

## Problem

Given the inorder and postorder traversal sequences of a binary tree (with no duplicate values), reconstruct the original tree.

Example:

```text
inorder   = [9, 3, 15, 20, 7]
postorder = [9, 15, 7, 20, 3]
→
      3
     / \
    9  20
      /  \
     15   7
```

Builds on the same technique as [bt from inorder and preorder](../bt%20from%20inorder%20and%20preorder/readme.md), mirrored for postorder.

---

## Intuition

**Postorder** lists a subtree's children *before* its root: `[left subtree, right subtree, ROOT]`. That means scanning postorder **backward** (from the end) visits nodes in `ROOT, right subtree, left subtree` order — the reverse of the usual root-first pattern, but still root-first overall once the scan direction is flipped. **Inorder**, as usual, lets a located root's position split the current range into its left and right subtrees.

---

## Approach

**`solve(idx, in, post, start, end)`** builds the subtree whose inorder values fall within `in[start..end]`, using `idx` (shared by reference across the recursion) to track the next unused postorder position, scanning **backward**:

1. Base case: `idx < 0`, or `start > end` (empty range) → `nullptr`.
2. `el = post[idx--]` — scanning postorder from the end, the next value encountered is always the root of the current subtree.
3. Create `root` with that value.
4. Find `elIndex`, `el`'s position within `in` — splits the current range into `[start, elIndex-1]` (left) and `[elIndex+1, end]` (right).
5. Recurse: `root->right = solve(idx, in, post, elIndex+1, end)` **before** `root->left = solve(idx, in, post, start, elIndex-1)` — **right before left**, matching the reversed scan order (root, then right, then left). Building left first would be wrong: it would consume postorder elements that actually belong to the right subtree, since `idx` only moves in one direction.
6. Return `root`.

**`buildTree(inorder, postorder)`** kicks off `solve` with `idx = postorder.size() - 1` (the last element, which is the overall root) and the full inorder range.

---

## Code

```cpp
class Solution {
  public:
    // Postorder is [left subtree, right subtree, ROOT] — so scanning postorder from the END gives
    // nodes in ROOT, right subtree, left subtree order. `idx` walks backward through postorder,
    // always pointing at "the next node to be built" (which is always a root, of some subtree,
    // when read in this reversed order).
    Node *buildTree(vector<int> &inorder, vector<int> &postorder) {
        int idx = postorder.size() - 1;
        return solve(idx, inorder, postorder, 0, inorder.size() - 1);
    }

    Node* solve(int &idx, vector<int> &in, vector<int> &post, int start, int end) {
        if(idx < 0 || start > end)
            return nullptr;

        int el = post[idx--]; // the current root (reading postorder backward: root comes before its subtrees)
        Node* root = new Node(el);
        // el's position in inorder splits [start, elIndex-1] = left subtree, [elIndex+1, end] = right subtree
        int elIndex = find(in.begin(), in.end(), el) - in.begin();

        // RIGHT must be built before LEFT here, mirroring the reversed scan order (root, then
        // right, then left) — building left first would consume postorder elements meant for
        // the right subtree, since idx only moves in one direction
        root->right = solve(idx, in, post, elIndex + 1, end);
        root->left = solve(idx, in, post, start, elIndex - 1);
        
        return root;
    }
};
```

---

## Example

Consider `inorder = [9, 3, 15, 20, 7]`, `postorder = [9, 15, 7, 20, 3]`:

```text
solve(idx=4, range=[0,4]): el=post[4]=3, idx=3; root=Node(3)
  elIndex of 3 = 1 -> left range=[0,0], right range=[2,4]

  (RIGHT first) solve(idx=3, range=[2,4]): el=post[3]=20, idx=2; root=Node(20)
    elIndex of 20 = 3 -> left range=[2,2], right range=[4,4]

    (RIGHT first) solve(idx=2, range=[4,4]): el=post[2]=7, idx=1; root=Node(7)
      elIndex of 7 = 4 -> left=[4,3] empty, right=[5,4] empty -> leaf
      returns Node(7)

    (then LEFT) solve(idx=1, range=[2,2]): el=post[1]=15, idx=0; root=Node(15)
      elIndex of 15 = 2 -> left=[2,1] empty, right=[3,2] empty -> leaf
      returns Node(15)

    returns Node(20) with right=7, left=15

  (then LEFT) solve(idx=0, range=[0,0]): el=post[0]=9, idx=-1; root=Node(9)
    elIndex of 9 = 0 -> left=[0,-1] empty, right=[1,0] empty -> leaf
    returns Node(9)

  returns Node(3) with right=20, left=9
```

Result matches the diagram above.

---

## Complexity

- **Time:** `O(n^2)` as written — `find()` linearly scans `in` for every node. (A precomputed value-to-index hashmap would bring this to `O(n)`.)
- **Space:** `O(n)` for the tree nodes, `O(h)` recursion stack.

---

## Pattern to Remember

```text
solve(&idx, in, post, start, end):   // idx starts at post.size()-1, moves BACKWARD
  if idx < 0 or start > end: return null
  el = post[idx--]              (reading backward: root comes before its subtrees)
  root = Node(el)
  elIndex = position of el in in[start..end]
  root.right = solve(idx, in, post, elIndex+1, end)   // RIGHT first
  root.left  = solve(idx, in, post, start, elIndex-1) // then LEFT
  return root
```

### Key Idea

> **Whichever direction a traversal is scanned, the "process root before children" rule must be matched by processing the TWO children in the order they appear from that same scanning direction — preorder scanned forward is root-left-right, so recurse left-then-right; postorder scanned backward is root-right-left, so recurse right-then-left. Getting this order backward silently misassigns subtree ranges rather than crashing.**
