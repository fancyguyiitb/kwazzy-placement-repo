# Diagonal Traversal of a Binary Tree

## Problem

Given the root of a binary tree, return its **diagonal traversal**: group nodes into diagonals, where every right child stays on the same diagonal as its parent, and every left child starts a new (deeper) diagonal. Return all diagonals concatenated, each one left-to-right (i.e. following right pointers) in the order it was started.

Example:

```text
         8
       /   \
      3     10
     / \      \
    1   6      14
       / \    /
      4   7  13
→ diagonal = [8, 10, 14, 3, 6, 7, 13, 1, 4]
```

---

## Intuition

Define a diagonal as "everything reachable by following only `right` pointers from some starting node." Moving `left` always drops you to the *next* diagonal; moving `right` always keeps you on the *same* diagonal. So each diagonal can be fully walked with a simple `while(node) { ...; node = node->right; }` loop — and any `left` child hit along the way is exactly the starting point of a diagonal that needs to be processed afterward. A queue naturally manages "which diagonals are left to process, in order."

---

## Approach

1. If `root` is null, return an empty result.
2. Push `root` onto a queue (it starts the first diagonal).
3. While the queue isn't empty:
   - Pop a node — this is the start of the next diagonal to process.
   - Walk it via `right` pointers: at each step, record the node's value, and if it has a `left` child, push that child onto the queue (it starts a new diagonal to be processed later).
4. Return the collected values.

---

## Code

```cpp
class Solution {
  public:
    // A "diagonal" is the set of nodes reachable from some starting node by following only RIGHT
    // pointers — so every node in a diagonal shares the same "diagonal distance" (conceptually:
    // going left moves to the NEXT diagonal, going right stays on the SAME diagonal). The queue
    // holds one representative per not-yet-processed diagonal: popping one and walking its entire
    // right-chain collects that whole diagonal in order, while any left children encountered along
    // the way are queued as the starting points of later (deeper) diagonals.
    vector<int> diagonal(Node *root) {
        vector<int> ans;
        if(!root)
            return ans;
        
        queue<Node*> q;
        q.push(root);

        while(!q.empty()) {
            Node* temp = q.front();
            q.pop();

            // walk this entire diagonal via right pointers, queuing any left children as the
            // start of a new diagonal to process later
            while(temp) {
                ans.push_back(temp->data);

                if(temp->left)
                    q.push(temp->left);
                
                temp = temp->right;
            }
        }

        return ans;
    }
};
```

---

## Example

Consider:

```text
         8
       /   \
      3     10
     / \      \
    1   6      14
       / \    /
      4   7  13
```

```text
q=[8]
pop 8: walk right-chain from 8:
  8 -> ans=[8]; left child 3 -> push to q=[3]; move to 8->right=10
  10 -> ans=[8,10]; no left child; move to 10->right=14
  14 -> ans=[8,10,14]; left child 13 -> push to q=[3,13]; move to 14->right=null -> stop

pop 3: walk right-chain from 3:
  3 -> ans=[...,3]; left child 1 -> push to q=[13,1]; move to 3->right=6
  6 -> ans=[...,3,6]; left child 4 -> push to q=[13,1,4]; move to 6->right=7
  7 -> ans=[...,3,6,7]; no left; move to 7->right=null -> stop

pop 13: walk right-chain from 13:
  13 -> ans=[...,13]; no left; no right -> stop

pop 1: walk right-chain from 1:
  1 -> ans=[...,1]; no left; no right -> stop

pop 4: walk right-chain from 4:
  4 -> ans=[...,4]; no left; no right -> stop
```

Final result: **`[8, 10, 14, 3, 6, 7, 13, 1, 4]`**.

---

## Complexity

- **Time:** `O(n)` — every node is visited exactly once (either as a right-chain step, or enqueued once as a left child).
- **Space:** `O(n)` for the queue in the worst case (a tree that's entirely left children).

---

## Pattern to Remember

```text
diagonal(root):
  if root == null: return []
  q = [root]; ans = []
  while q not empty:
    node = q.pop_front()
    while node:
      ans.append(node.data)
      if node.left: q.push(node.left)
      node = node.right
  return ans
```

### Key Idea

> **"Diagonal" traversal is really just "group by number of left-turns taken from the root" — following right pointers never changes that count, so a queue of pending diagonal-starts plus a right-chain walk is all that's needed, with no explicit distance/level bookkeeping required.**
