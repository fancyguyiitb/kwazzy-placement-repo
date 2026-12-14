# Top View of a Binary Tree

## Problem

Given the root of a binary tree, return the nodes visible when looking at the tree from directly above — for each vertical "column" of the tree, the topmost (shallowest) node in that column, left to right.

Example:

```text
        1
       / \
      2   3
       \
        4
→ top view = [2, 1, 3]
  (column -1: node 2; column 0: node 1; column 1: node 3 — node 4 at column 0 is hidden below node 1)
```

Cross-references [Bottom view of BT](../bottom%20view%20of%20BT%20copy/readme.md) — identical technique, with the opposite "keep which node" rule.

---

## Intuition

Assign every node a **horizontal distance (HD)**: the root is at HD `0`, a left child is `parent HD - 1`, a right child is `parent HD + 1`. Two nodes share a column exactly when they share an HD. Doing a **level-order (BFS)** traversal while tracking HD means nodes are visited shallowest-first — so the *first* node encountered at any given HD is guaranteed to be the topmost one in that column. Recording only the first arrival per HD (and ignoring any later, deeper node at the same HD) directly gives the top view.

---

## Approach

1. If `root` is null, return an empty result.
2. BFS with a queue of `{node, hd}` pairs, starting from `{root, 0}`.
3. For each popped `(node, hd)`: if `hd` hasn't been seen before, record `node->data` for that `hd` (first arrival = topmost).
4. Enqueue `{node->left, hd-1}` and `{node->right, hd+1}` if they exist.
5. Once BFS finishes, read the recorded values out in HD order (ascending) — using a sorted `map<int,int>` gives this ordering for free — to get left-to-right view order.

---

## Code

```cpp
class Solution {
  public:
    // "Horizontal distance" (HD) assigns each node a column: root=0, left child=parent-1,
    // right child=parent+1. The top view is the FIRST node encountered at each HD. Since this is
    // a level-order BFS, the first node reached at a given HD is always the shallowest (topmost)
    // one — any later node at that same HD, found deeper in the tree, is correctly ignored.
    vector<int> topView(Node *root) {
        queue<pair<Node*, int>> q; // pair of node and its horizontal distance
        map<int, int> m; // map (sorted by HD) to store the first node at each horizontal distance
        vector<int> ans;

        if(!root)
            return ans;
        
        q.push({root, 0}); // root has horizontal distance 0

        while(!q.empty()) {
            auto front = q.front();
            q.pop();

            
            int hd = front.second; // horizontal distance
            Node* frontNode = front.first;

            if(m.find(hd) == m.end()) { // if this horizontal distance hasn't been encountered before
                m[hd] = frontNode->data; // store the node's data for this horizontal distance
            }

            if(frontNode->left)
                q.push({frontNode->left, hd - 1}); // left child has horizontal distance -1
            if(frontNode->right)
                q.push({frontNode->right, hd + 1}); // right child has horizontal distance +1
        }

        // map is sorted by HD ascending, so iterating it directly gives left-to-right view order
        for(auto it : m) {
            ans.push_back(it.second);
        }
        return ans; // return the top view nodes in order of their horizontal distances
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
q=[(1,0)]
pop (1,0): hd=0 not seen -> m[0]=1; push (2,-1), (3,1) -> q=[(2,-1),(3,1)]
pop (2,-1): hd=-1 not seen -> m[-1]=2; push (4,0) (2 has no left) -> q=[(3,1),(4,0)]
pop (3,1): hd=1 not seen -> m[1]=3; no children -> q=[(4,0)]
pop (4,0): hd=0 ALREADY seen (m[0]=1) -> skip; no children -> q=[]

m (sorted by HD): {-1: 2, 0: 1, 1: 3}
```

`topView(root)` returns **`[2, 1, 3]`**.

---

## Complexity

- **Time:** `O(n log n)` — `O(n)` BFS, with `O(log n)` per `map` insertion/lookup.
- **Space:** `O(n)` for the queue and the map.

---

## Pattern to Remember

```text
topView(root):
  if root == null: return []
  q = [(root, hd=0)]; m = {}   (sorted map, HD -> value)
  while q not empty:
    (node, hd) = q.pop_front()
    if hd not in m: m[hd] = node.data   (keep FIRST = shallowest)
    if node.left:  q.push((node.left,  hd-1))
    if node.right: q.push((node.right, hd+1))
  return values of m, in HD order
```

### Key Idea

> **BFS visits nodes in strictly non-decreasing depth order, so "first node seen at a given horizontal distance" and "shallowest node in that column" are the same thing — this turns a visibility problem into a simple first-write-wins bookkeeping exercise, no explicit depth comparison needed.**
