# Level Order Traversal of a Binary Tree

## Problem

Given the root of a binary tree, return its **level order traversal** — the values visited level by level, left to right, flattened into a single list.

Example:

```text
      1
     / \
    2   3
   /
  4
→ [1, 2, 3, 4]
```

---

## Intuition

A queue is a FIFO structure, which naturally processes nodes in discovery order. Starting with just the root in the queue, popping a node and immediately pushing its children means every node at depth `d` gets enqueued before any node at depth `d+1` — so popping the queue one at a time produces exactly level-by-level, left-to-right order, with no need to track levels explicitly (this variant doesn't need per-level grouping, just the flat sequence).

---

## Approach

1. If `root` is null, return an empty result.
2. Push `root` onto a queue.
3. While the queue isn't empty:
   - Pop the front node, append its value to the answer.
   - Push its left child (if any), then its right child (if any) — left before right to preserve left-to-right order.
4. Return the answer.

---

## Code

```cpp
class Solution {
  public:
    // Standard BFS: a queue naturally processes nodes in the order they were discovered, which is
    // exactly level-by-level, left-to-right order (each node's children are enqueued right after
    // it, so they're processed only after every node already in the queue at that level).
    vector<int> levelOrder(Node* root) {
        vector<int> ans;
        if(!root)
            return ans;

        queue<Node*> q;
        q.push(root);

        while(!q.empty()) {
            Node* node = q.front();
            q.pop();
            ans.push_back(node->data);

            if(node->left)
                q.push(node->left);
            if(node->right)
                q.push(node->right);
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
   /
  4
```

```text
q=[1]
pop 1 -> ans=[1], push 2, push 3 -> q=[2,3]
pop 2 -> ans=[1,2], push 4 (no right) -> q=[3,4]
pop 3 -> ans=[1,2,3], no children -> q=[4]
pop 4 -> ans=[1,2,3,4], no children -> q=[]
```

`levelOrder(root)` returns **`[1, 2, 3, 4]`**.

---

## Complexity

- **Time:** `O(n)` — every node pushed and popped exactly once.
- **Space:** `O(w)` for the queue, where `w` is the maximum width of the tree (up to `O(n)` for a completely full last level); `O(n)` for the output.

---

## Pattern to Remember

```text
levelOrder(root):
  if root == null: return []
  q = [root]; ans = []
  while q not empty:
    node = q.pop_front()
    ans.append(node.data)
    if node.left: q.push(node.left)
    if node.right: q.push(node.right)
  return ans
```

### Key Idea

> **A FIFO queue is the natural data structure for level-order traversal because it processes nodes in exactly the order they were discovered — no distance tracking, level counters, or recursion needed to get left-to-right, top-to-bottom order for free.**
