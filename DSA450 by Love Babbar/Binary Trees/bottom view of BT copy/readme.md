# Bottom View of a Binary Tree

## Problem

Given the root of a binary tree, return the nodes visible when looking at the tree from directly below — for each vertical "column" of the tree, the bottommost (deepest) node in that column, left to right.

Example:

```text
        1
       / \
      2   3
       \
        4
→ bottom view = [2, 4, 3]
  (column -1: node 2; column 0: node 4 — hides node 1, which is shallower; column 1: node 3)
```

Builds on the same horizontal-distance technique as [Top view of BT](../top%20view%20of%20BT/readme.md) — just flips which node wins at each column.

---

## Intuition

Same **horizontal distance (HD)** setup as the top view: root at HD `0`, left child `HD-1`, right child `HD+1`, with a level-order BFS visiting nodes shallowest-first. The difference: instead of keeping only the *first* node seen at each HD, **always overwrite** the stored value. Since BFS processes every shallower level before any deeper one, whichever node is visited *last* at a given HD is guaranteed to be the deepest (bottommost) one in that column — overwriting naturally keeps that final, deepest value.

---

## Approach

1. If `root` is null, return an empty result.
2. BFS with a queue of `{node, hd}` pairs, starting from `{root, 0}`.
3. For each popped `(node, hd)`: **unconditionally** set `m[hd] = node->data`, overwriting whatever was there before.
4. Enqueue `{node->left, hd-1}` and `{node->right, hd+1}` if they exist.
5. Once BFS finishes, read the recorded values out in HD order (ascending), via the sorted `map<int,int>`, to get left-to-right view order.

---

## Code

```cpp
class Solution {
  public:
    // Mirror of "top view": same horizontal-distance BFS, but the map entry for each HD is
    // ALWAYS overwritten (not just set once) — so by the time BFS finishes, each HD holds
    // whichever node was visited LAST at that column, which is always the deepest (bottommost)
    // one, since BFS processes shallower levels strictly before deeper ones.
    vector<int> bottomView(Node *root) {
        queue<pair<Node*, int>> q; // pair of node and its horizontal distance
        map<int, int> m; // map (sorted by HD) to store the LAST (deepest) node seen at each HD
        vector<int> ans;

        if(!root)
            return ans;
        
        q.push({root, 0}); // root has horizontal distance 0

        while(!q.empty()) {
            auto front = q.front();
            q.pop();

            
            int hd = front.second; // horizontal distance
            Node* frontNode = front.first;

            m[hd] = frontNode->data; // store the node's data for this horizontal distance (overwrites previous if exists)

            if(frontNode->left)
                q.push({frontNode->left, hd - 1}); // left child has horizontal distance -1
            if(frontNode->right)
                q.push({frontNode->right, hd + 1}); // right child has horizontal distance +1
        }

        // map is sorted by HD ascending, so iterating it directly gives left-to-right view order
        for(auto it : m) {
            ans.push_back(it.second);
        }
        return ans; // return the bottom view nodes in order of their horizontal distances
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
pop (1,0): m[0]=1; push (2,-1), (3,1) -> q=[(2,-1),(3,1)]
pop (2,-1): m[-1]=2; push (4,0) (2 has no left) -> q=[(3,1),(4,0)]
pop (3,1): m[1]=3; no children -> q=[(4,0)]
pop (4,0): m[0]=4   (OVERWRITES the earlier m[0]=1 — 4 is deeper than 1, so it wins)
            no children -> q=[]

m (sorted by HD): {-1: 2, 0: 4, 1: 3}
```

`bottomView(root)` returns **`[2, 4, 3]`**.

---

## Complexity

- **Time:** `O(n log n)` — `O(n)` BFS, with `O(log n)` per `map` insertion.
- **Space:** `O(n)` for the queue and the map.

---

## Pattern to Remember

```text
bottomView(root):
  if root == null: return []
  q = [(root, hd=0)]; m = {}   (sorted map, HD -> value)
  while q not empty:
    (node, hd) = q.pop_front()
    m[hd] = node.data   (ALWAYS overwrite — keep LAST = deepest)
    if node.left:  q.push((node.left,  hd-1))
    if node.right: q.push((node.right, hd+1))
  return values of m, in HD order
```

### Key Idea

> **Top view and bottom view are the exact same BFS with one bookkeeping rule flipped: "keep the first value written per key" vs. "keep the last value written per key" — because BFS guarantees shallower nodes are always processed before deeper ones at the same column, that single rule swap is the entire difference between the two problems.**
