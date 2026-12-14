# Convert a (Possibly Skewed) BST into a Balanced BST

## Problem

Given the root of a BST that may be arbitrarily unbalanced (e.g. a left- or right-skewed chain), rebuild it into a height-balanced BST containing the same values.

Example:

```text
1
 \
  2
   \
    3
     \
      4
→
      3
     / \
    1   4
     \
      2
```

---

## Intuition

A BST's inorder traversal is *always* sorted, no matter how skewed the tree's shape is. So the fix is a full rebuild: flatten the tree into a sorted array via inorder traversal (discarding its original, possibly bad, shape entirely), then build a brand-new tree from that sorted array by always picking the **middle** element as each subtree's root — the same "binary search on a sorted array" idea, applied to tree construction. Choosing the middle element at every level guarantees the two halves are as close to equal size as possible, which is exactly what keeps the resulting tree's height `O(log n)`.

---

## Approach

**`balanceBST(root)`**:
1. Collect the tree's inorder traversal into `in` (a sorted array).
2. Build a fresh tree from `in` via `buildTree(in, 0, in.size()-1)`.

**`buildTree(in, start, end)`**:
1. Base case: `start > end` (empty range) → `nullptr`.
2. `mid = start + (end - start) / 2` — the middle index of the current range.
3. Create `root` from `in[mid]`.
4. Recurse: `root->left = buildTree(in, start, mid-1)`, `root->right = buildTree(in, mid+1, end)`.
5. Return `root`.

**`inorder(root, in)`** — standard inorder traversal, appending values to `in`.

---

## Code

```cpp
class Solution {
  public:
    // A BST's inorder traversal is always sorted, regardless of how skewed/unbalanced the tree
    // is — so flattening to a sorted array first, then rebuilding, discards the original
    // (possibly bad) shape entirely and replaces it with a fresh, provably balanced one.
    Node* balanceBST(Node* root) {
        vector<int> in;
        inorder(root, in);
        
        return buildTree(in, 0, in.size() - 1);
    }
    
    // Always picks the MIDDLE element of the current range as the root, so the left and right
    // halves are as close to equal size as possible at every level — this is what guarantees the
    // resulting tree has height O(log n) regardless of the input order.
    Node* buildTree(vector<int> &in, int start, int end) {
        //range collapsed, return nullptr
        if(start > end)
            return nullptr;
            
        int mid = start + (end - start) / 2;
        
        Node* root = new Node(in[mid]);
        
        root->left = buildTree(in, start, mid - 1);
        root->right = buildTree(in, mid + 1, end);
        
        return root;
    }
    
    void inorder(Node* root, vector<int> &in) {
        if(!root)
            return;
        inorder(root->left, in);
        in.push_back(root->data);
        inorder(root->right, in);
    }
};
```

---

## Example

Consider the right-skewed chain `1 -> 2 -> 3 -> 4` (all right children):

```text
inorder(root) = [1, 2, 3, 4]

buildTree([1,2,3,4], 0, 3): mid=1 -> root=2
  left = buildTree([1,2,3,4], 0, 0): mid=0 -> root=1 (leaf)
  right = buildTree([1,2,3,4], 2, 3): mid=2 -> root=3
    left = buildTree(2,1): empty -> null
    right = buildTree(3,3): mid=3 -> root=4 (leaf)
```

Result:

```text
      2
     / \
    1   3
         \
          4
```

(Height 3, vs. the original chain's height 4 — balanced, though the exact shape depends on which half gets the "extra" element when the range size is even.)

---

## Complexity

- **Time:** `O(n)` — `O(n)` for the inorder flatten, `O(n)` for rebuilding (each of the `n` values becomes exactly one node).
- **Space:** `O(n)` for the `in` array, plus `O(log n)` recursion stack for the balanced rebuild (vs. potentially `O(n)` for the original skewed tree's own recursion depth).

---

## Pattern to Remember

```text
balanceBST(root):
  in = inorder(root)                         (always sorted, regardless of tree shape)
  return buildTree(in, 0, in.size()-1)

buildTree(in, start, end):
  if start > end: return null
  mid = start + (end-start)/2
  root = Node(in[mid])
  root.left = buildTree(in, start, mid-1)
  root.right = buildTree(in, mid+1, end)
  return root
```

### Key Idea

> **Any BST's inorder traversal is sorted, independent of its shape — which means "rebalance a BST" and "build a balanced BST from a sorted array" are literally the same problem, and the messier original tree structure can simply be thrown away rather than repaired in place.**
