# Distance Between Two Nodes of a Binary Tree

## Problem

Given the root of a binary tree and two values `a`, `b` known to exist in the tree, find the number of edges on the path between them.

Example:

```text
      1
     / \
    2   3
   / \
  4   5
→ dist(4, 5) = 2   (4 -> 2 -> 5)
→ dist(4, 3) = 3   (4 -> 2 -> 1 -> 3)
```

Builds on [Find lca in bt](../Find%20lca%20in%20bt/readme.md) — the LCA is the pivot point the shortest path always passes through.

---

## Intuition

The shortest path between any two nodes in a tree always passes through their **LCA** — go down from the LCA to one node, then down from the LCA to the other. So the answer decomposes into two independent subproblems: find the LCA, then find `distance(LCA, a) + distance(LCA, b)`, where `distance(root, x)` is just "depth of `x` below `root`".

---

## Approach

**`findDist(root, a, b)`**:
1. Find `common = lca(root, a, b)`.
2. Return `distance(common, a) + distance(common, b)`.

**`distance(root, a)`** — depth of node `a` below `root`, post-order style:
1. Base case: `root == nullptr` → `-1` (not found down this path).
2. If `root->data == a` → `0` (found it right here).
3. Recurse into both children: `leftAns = distance(root->left, a)`, `rightAns = distance(root->right, a)`.
4. Whichever side returned something other than `-1` is the side `a` lives on — return `1 + that value`.
5. If neither side found it, return `-1`.

**`lca(root, a, b)`** — the standard LCA search (same as the sibling "Find lca in bt" problem).

---

## Bug found and fixed

**Exponential blowup in `distance()`:** the final `return` lines re-called `distance(root->left, a)` / `distance(root->right, a)` a **second time** instead of reusing the already-computed `leftAns`/`rightAns`:

```cpp
// before (buggy):
if(leftAns != -1)
    return 1 + distance(root->left, a);   // recomputes the whole subtree search again!
```

The answer this produced was still numerically correct (the recursion is deterministic), but every node along the path to `a` redid its *entire* subtree search a second time — and that redone search itself contains the same doubling, compounding at every level. The result is exponential blowup instead of the expected `O(n)`.

**Confirmed via a compiled test** on a left-skewed chain of increasing depth, counting total calls to `distance`:

```text
depth=5  -> 47 calls
depth=10 -> 1,535 calls
depth=15 -> 49,151 calls
depth=20 -> 1,572,863 calls
depth=25 -> 50,331,647 calls   (roughly doubling per unit of depth)
```

**Fix:** reuse the already-computed values instead of recursing again:

```cpp
if(leftAns != -1)
    return 1 + leftAns;
if(rightAns != -1)
    return 1 + rightAns;
```

**Re-verified** with the same harness after the fix — call count is now linear (`2 * depth`, e.g. 50 calls at depth 25 instead of ~50 million), and all distances (including a branching-tree sanity check: `dist(4,5)=2`, `dist(4,3)=3` on the example above) remain correct.

---

## Code

```cpp
class Solution {
  public:
    int findDist(Node* root, int a, int b) {
        //shotest distance will always go from LCA
        Node* common = lca(root, a, b);
        return distance(common, a) + distance(common, b);
    }
    
    // Distance from root down to the node with value `a`, or -1 if `a` isn't in this subtree.
    int distance(Node* root, int a) {
        if(!root)
            return -1;
        if(root->data == a)
            return 0;

        int leftAns = distance(root->left, a);
        int rightAns = distance(root->right, a);

        // BUG FIX: this used to call `distance(root->left, a)` / `distance(root->right, a)` again
        // here instead of reusing leftAns/rightAns above. The answer was still correct (same
        // deterministic recursion), but every node on the path to `a` redid its entire subtree
        // search a second time, causing EXPONENTIAL blowup — confirmed via a skewed test tree where
        // call count roughly doubled per unit of depth (e.g. ~50 million calls at depth 25 for an
        // O(n) problem). Reusing the already-computed leftAns/rightAns restores O(n) behavior.
        if(leftAns != -1)
            return 1 + leftAns;

        if(rightAns != -1)
            return 1 + rightAns;

        return -1;
    }
    
    // Standard LCA search (see "Find lca in bt") — assumes both a and b exist in the tree.
    Node* lca(Node* root, int a, int b) {
        if(!root)
            return nullptr;
        if(root->data == a || root->data == b)
            return root;
            
        Node* left = lca(root->left, a, b);
        Node* right = lca(root->right, a, b);
        
        if(!left && right)
            return right;
        else if(left && !right)
            return left;
        else if(left && right)
            return root;
        return nullptr;
    }
};
```

---

## Example

Consider `findDist(root, 4, 5)` on:

```text
      1
     / \
    2   3
   / \
  4   5
```

```text
lca(root, 4, 5):
  lca(2): left=lca(4)=node4, right=lca(5)=node5 -> both found -> returns node 2
  common = node 2

distance(2, 4): root->data=2 != 4
  leftAns=distance(4,4)=0, rightAns=distance(5,4)=-1
  leftAns != -1 -> return 1+0 = 1

distance(2, 5): root->data=2 != 5
  leftAns=distance(4,5)=-1, rightAns=distance(5,5)=0
  rightAns != -1 -> return 1+0 = 1

findDist = 1 + 1 = 2
```

Matches the expected path `4 -> 2 -> 5` (2 edges).

---

## Complexity

- **Time:** `O(n)` — `lca` is one `O(n)` pass, `distance` is called twice, each `O(n)`.
- **Space:** `O(h)` recursion stack, where `h` is the tree's height.

---

## Pattern to Remember

```text
findDist(root, a, b):
  common = lca(root, a, b)
  return distance(common, a) + distance(common, b)

distance(root, x):
  root == null: -1
  root.data == x: 0
  leftAns = distance(root.left, x); rightAns = distance(root.right, x)
  leftAns != -1: return 1 + leftAns      (NOT 1 + distance(root.left, x) again!)
  rightAns != -1: return 1 + rightAns
  return -1
```

### Key Idea

> **Any tree-distance problem decomposes cleanly via the LCA: go down to one node, down to the other, and add. But the classic trap when writing the "depth of x below root" helper is recursing a second time to get the value you already computed on the line above — always reuse `leftAns`/`rightAns` rather than re-calling the recursive function, or an O(n) traversal silently becomes exponential.**
