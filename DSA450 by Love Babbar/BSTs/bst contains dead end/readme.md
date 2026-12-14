# BST Contains Dead End

## Problem

Given the root of a BST containing only positive integer values, determine whether it contains a **dead end** — a leaf node such that no new node (with a positive integer value) could legally be inserted as its child without violating the BST property.

Example:

```text
        8
       / \
      5   10
     / \  /
    1  7 9
→ isDeadEnd = true   (leaf 9: its legal range is [9, 9] — lower bound 8+1=9 from the earlier
  right move at the root, and upper bound 10-1=9 from the left move into 10's subtree — both
  bounds land on exactly 9, matching 9's own value, so there's no room for a child on either side)
```

---

## Intuition

Track, for every node, the **range of values `[low, high]` that could still legally be placed at this exact position** in the tree (given everything above it in the BST). Moving left narrows the upper bound to `parent.data - 1` (everything in a left subtree must be smaller than the parent); moving right raises the lower bound to `parent.data + 1`. A **leaf** is a dead end exactly when its own value is the *only* value left in its range (`low == high`) — meaning there's no room below it (for a left child) or above it (for a right child) within the legal bounds inherited from its ancestors.

---

## Approach

**`solve(root, low, high)`** — `[low, high]` is the range of values legally insertable at `root`'s position:

1. Base case: `root == nullptr` → `false` (nothing here, not a dead end).
2. If `root` is a leaf **and** `low == high` (its own value is the sole legal value for this position) → `true`, a dead end found.
3. Recurse: `leftAns = solve(root->left, low, root->data - 1)` (left subtree's range narrows the upper bound) and `rightAns = solve(root->right, root->data + 1, high)` (right subtree's range raises the lower bound).
4. Return `leftAns || rightAns` — a dead end anywhere in the tree makes the whole answer `true`.

**`isDeadEnd(root)`** kicks off `solve(root, 1, INT_MAX)` — the root's position can legally hold anything from `1` (smallest positive integer) up to `INT_MAX`.

---

## Code

```cpp
class Solution {
  public:
    // A "dead end" is a leaf node where NO new node could legally be inserted as its child,
    // assuming values are positive integers (>= 1). At any node, [low, high] is the range of
    // values that COULD still be placed at this position without breaking the BST property —
    // that range narrows at every step (a left move caps the upper bound at parent.data-1, a
    // right move raises the lower bound to parent.data+1). A leaf is dead exactly when its own
    // value is the ONLY value left in its range (low == high) — there's no room on either side
    // to insert a child (one fewer value below it, one more above, and both are out of bounds).
    bool isDeadEnd(Node *root) {
        // Code here
        return solve(root, 1, INT_MAX); 
    }

    bool solve(Node* root, int low, int high) {
        if(!root)
            return false;

        if(!root->left && !root->right && low == high)
            return true;

        bool leftAns = solve(root->left, low, root->data - 1);
        bool rightAns = solve(root->right, root->data + 1, high);

        return leftAns || rightAns;
    }
};
```

---

## Example

Consider the tree built by inserting `8, 5, 1, 7, 10, 9` in order:

```text
        8
       / \
      5   10
     / \  /
    1  7 9
```

```text
solve(8, 1, INT_MAX): not leaf -> recurse
  solve(5, 1, 7): not leaf -> recurse
    solve(1, 1, 4): leaf, low=1,high=4, 1 != 4 -> false
    solve(7, 6, 7): leaf, low=6,high=7, 6 != 7 -> false (room exists: value 6 could be 7's left child)
    -> both false -> solve(5,...) = false
  solve(10, 9, INT_MAX): not leaf -> recurse
    solve(9, 9, 9): leaf, low=9, high=9, EQUAL -> true!   (9's own value is the only value left
                                                            in its legal range — no room to insert
                                                            a left OR right child)
    -> leftAns=true -> solve(10,...) = true
  -> leftAns(5 subtree)=false, rightAns(10 subtree)=true -> overall true
```

`isDeadEnd(root)` returns **true** — the dead end is leaf node `9`.

For contrast, a lone single-node tree with value `1` is **not** a dead end: `solve(1, 1, INT_MAX)` has `low=1, high=INT_MAX`, which aren't equal (there's still room for a right child anywhere in `2..INT_MAX`). A dead end requires both the lower and upper bounds to get squeezed down to the leaf's exact value, which typically takes a few levels of nested BST structure to arrange — as seen above, where the lower bound climbs from the right move at the root and the upper bound drops from the left move into `10`'s subtree, meeting exactly at `9`.

---

## Complexity

- **Time:** `O(n)` — every node visited once.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
solve(node, low, high):
  node == null: false
  node is leaf and low == high: true   (its value is the ONLY legal value here — no room to insert)
  leftAns = solve(node.left, low, node.data - 1)
  rightAns = solve(node.right, node.data + 1, high)
  return leftAns or rightAns
```

### Key Idea

> **Tracking the legal value-range for each tree POSITION (not just each node's own value) is what lets a leaf's "dead end" status be checked locally — once that range has narrowed to exactly one value, and the leaf already holds it, there's provably nowhere left to insert a child without violating the BST ordering invariant.**
