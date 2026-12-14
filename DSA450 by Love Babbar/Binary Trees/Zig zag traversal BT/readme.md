# Zig-Zag (Spiral) Traversal of a Binary Tree

## Problem

Given the root of a binary tree, return its level-order traversal where levels **alternate direction**: the first level left-to-right, the second right-to-left, the third left-to-right, and so on.

Example:

```text
        1
       / \
      2   3
     / \ / \
    4  5 6  7
→ zigzag = [1, 3, 2, 4, 5, 6, 7]
  (level0 L->R: [1]; level1 R->L: [3,2]; level2 L->R: [4,5,6,7])
```

Builds on the same BFS mechanism as [Level order traversal](../Level%20order%20traversal/readme.md), with an added per-level direction flip.

---

## Intuition

Do a normal level-order BFS, processing one full level at a time (using `queue.size()` at the start of each round to know exactly how many nodes belong to the current level). Collect each level's values into a temporary buffer first, rather than appending straight to the answer — that buffer can then be appended either forwards or backwards depending on a toggled `leftToRight` flag, which flips after every level.

---

## Approach

1. If `root` is null, return an empty result.
2. BFS with a queue, starting from `root`; track a `leftToRight` flag, starting `true`.
3. While the queue isn't empty:
   - `size = q.size()` — the exact number of nodes in the current level.
   - Pop exactly `size` nodes, collecting their values into a `temp` buffer (and enqueueing their children as usual, left then right).
   - If `leftToRight`, append `temp` to `ans` in order; otherwise append it in reverse.
   - Flip `leftToRight`.
4. Return `ans`.

---

## Bug found and fixed

**Null-pointer crash on an empty tree:** the original code did `q.push(root)` unconditionally with no null check — for `root == nullptr`, a null pointer got pushed into the queue, and the loop then dereferenced it with `frontNode->data`, crashing. This is the same bug found and fixed in [Level order reverse](../Level%20order%20reverse/readme.md).

**Confirmed via a compiled test:** calling `zigZagTraversal(nullptr)` segfaulted (exit code 139 / SIGSEGV).

**Fix:** added `if(!root) return ans;` before touching the queue.

**Re-verified:** empty-tree input now safely returns size `0`, and the example tree above still correctly produces `[1, 3, 2, 4, 5, 6, 7]`.

---

## Code

```cpp
class Solution {
  public:
    // Level-order BFS, same mechanism as "Level order traversal", but each level's values are
    // collected into a temporary buffer first and only appended to `ans` AFTER deciding whether
    // this level reads left-to-right or right-to-left (alternating every level).
    vector<int> zigZagTraversal(Node* root) {
        vector<int> ans;

        // BUG FIX: original code unconditionally did `q.push(root)` with no null check, so an
        // empty tree pushed a nullptr into the queue; the loop then did `frontNode->data` on that
        // nullptr and crashed. Confirmed via a compiled test: zigZagTraversal(nullptr) segfaulted
        // (same bug as in "Level order reverse" — guarding against it here matches that fix).
        if(!root)
            return ans;

        queue<Node*> q;
        q.push(root);
        bool leftToRight = true;

        while(!q.empty()) {
            int size = q.size();
            vector<int> temp;
            for(int i=0; i < size; i++) {
                Node* frontNode = q.front();
                q.pop();

                temp.push_back(frontNode->data);

                if(frontNode->left)
                    q.push(frontNode->left);
                if(frontNode->right)
                    q.push(frontNode->right);
            }

            if(leftToRight) {
                for(auto it : temp)
                    ans.push_back(it);
            } else {
                for(int i = temp.size() - 1; i >= 0; i--)
                    ans.push_back(temp[i]);
            }
            leftToRight = !leftToRight;
        }
        return ans;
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
     / \ / \
    4  5 6  7
```

```text
q=[1], leftToRight=true
size=1: pop 1 -> temp=[1]; push 2, 3 -> q=[2,3]
  leftToRight=true -> ans += [1] -> ans=[1]; flip -> leftToRight=false

size=2: pop 2 -> temp=[2]; push 4,5 -> q=[3,4,5]
        pop 3 -> temp=[2,3]; push 6,7 -> q=[4,5,6,7]
  leftToRight=false -> ans += reverse([2,3])=[3,2] -> ans=[1,3,2]; flip -> leftToRight=true

size=4: pop 4,5,6,7 -> temp=[4,5,6,7]; no children
  leftToRight=true -> ans += [4,5,6,7] -> ans=[1,3,2,4,5,6,7]; flip
```

`zigZagTraversal(root)` returns **`[1, 3, 2, 4, 5, 6, 7]`**.

---

## Complexity

- **Time:** `O(n)` — every node pushed and popped exactly once.
- **Space:** `O(w)` for the queue, where `w` is the maximum width of the tree; `O(n)` for the output and temporary buffers.

---

## Pattern to Remember

```text
zigZagTraversal(root):
  if root == null: return []
  q = [root]; ans = []; leftToRight = true
  while q not empty:
    size = q.size()
    temp = []
    repeat size times:
      node = q.pop_front(); temp.append(node.data)
      if node.left:  q.push(node.left)
      if node.right: q.push(node.right)
    ans += (leftToRight ? temp : reverse(temp))
    leftToRight = !leftToRight
  return ans
```

### Key Idea

> **Zig-zag traversal is plain level-order BFS with the direction decision deferred — collect each level into a buffer first, THEN decide forwards or backwards, rather than trying to traverse backwards in-place (which the queue's FIFO order doesn't support directly).**
