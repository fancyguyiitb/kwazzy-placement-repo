# Count Balanced Binary Trees of Height H

## Problem

Given a height `h`, count the number of distinct **height-balanced binary trees** (AVL-balanced: for every node, the heights of its left and right subtrees differ by at most `1`) of exactly height `h`. Nodes are unlabeled — only the tree *shape* matters.

Examples:

```text
h = 0 → 1   (the empty tree)
h = 1 → 1   (a single node)
h = 2 → 3
h = 3 → 15
```

---

## Intuition

A tree of height `h` is built from a root plus two subtrees. For the whole tree to stay AVL-balanced, the two subtrees' heights can differ by **at most `1`**, and for the overall tree to have height exactly `h`, at least one subtree must have height `h-1`. That leaves exactly two possible height combinations for the pair of subtrees: `(h-1, h-1)` or `(h-1, h-2)` (in either left/right order). So the count of trees of height `h` can be expressed purely in terms of the counts of trees of height `h-1` and `h-2` — a clean recurrence.

---

## Approach

**`countBT(h)`** just calls `solveRec(h)`.

**`solveRec(h)`:**

1. Base cases: `h == 0` (empty tree) or `h == 1` (single node) → `1` each — there's exactly one shape in both cases.
2. Let `left = solveRec(h-1)` (count of balanced trees of height `h-1`) and `right = solveRec(h-2)` (count of balanced trees of height `h-2`).
3. Combine over the 3 valid subtree-height pairings for a tree of height `h`:
   - `(h-1, h-1)`: choose the left subtree in `left` ways and the right subtree in `left` ways, independently → `left * left`.
   - `(h-1, h-2)`: left subtree from `left` ways, right subtree from `right` ways → `left * right`.
   - `(h-2, h-1)`: the mirror of the above → another `left * right`.
4. Return `left*left + 2*left*right`.

Note: this is plain (unmemoized) recursion — `solveRec(h-1)` and `solveRec(h-2)` each branch further and their subproblems overlap heavily, making this exponential in `h`. Caching results in a `dp[]` array (top-down memoization, or building bottom-up from `h=0`) would bring it down to `O(h)`.

---

## Code

```cpp
class Solution {
  public:
    int countBT(int h) {
        return solveRec(h);
    }

    int solveRec(int h) {
        // base cases: an empty tree (h=0) and a single node (h=1) are each exactly 1 balanced tree
        if(h == 0 || h == 1)
            return 1;
            
        //left and right subtrees can have heights (h-1, h-1), (h-1, h-2) or (h-2, h-1), and the total number of trees is the product of the number of trees in the left and right subtrees for each case
        // left = count of balanced trees of height h-1, right = count of balanced trees of height h-2
        // (an AVL-balanced tree of height h needs its two subtrees' heights to differ by at most 1,
        // so one subtree is height h-1 and the other is either h-1 or h-2)
        int left = solveRec(h - 1);
        int right = solveRec(h - 2);

        // 3 shape combinations for the subtree heights, each contributing a product of counts:
        //   (h-1, h-1) -> left * left        one way to pick each subtree independently
        //   (h-1, h-2) -> left * right        \_ symmetric, so doubled together
        //   (h-2, h-1) -> right * left        /
        return left * left + 2 * left * right;

        // NOTE: this is plain (unmemoized) recursion — solveRec(h-1) and solveRec(h-2) each recurse
        // further and overlap heavily, so this is exponential in h. Caching solveRec(h) in a dp[]
        // array (or building it bottom-up from h=0) would bring it down to O(h).
    }
};
```

---

## Example

Consider `h = 3`:

```text
solveRec(0) = 1
solveRec(1) = 1
solveRec(2): left=solveRec(1)=1, right=solveRec(0)=1 → 1*1 + 2*1*1 = 1 + 2 = 3
solveRec(3): left=solveRec(2)=3, right=solveRec(1)=1 → 3*3 + 2*3*1 = 9 + 6 = 15
```

`countBT(3)` returns **15**.

---

## Complexity

- **Time:** `O(2^h)` — every call spawns two more calls with heavy overlap (`solveRec(h-2)` is recomputed independently within both the `h-1` and `h-2` subtrees), classic exponential recursion without memoization.
- **Space:** `O(h)` recursion depth.

---

## Pattern to Remember

```text
solveRec(h):
  h == 0 or h == 1 → 1
  left  = solveRec(h-1)
  right = solveRec(h-2)
  return left*left + 2*left*right    // (h-1,h-1) + (h-1,h-2) + (h-2,h-1)
```

### Key Idea

> **The AVL balance condition ("subtree heights differ by at most 1") collapses an apparently open-ended tree-shape-counting problem into a clean two-term recurrence — because it pins down exactly which height pairs are even possible for the two subtrees of a height-`h` tree, turning tree counting into simple integer arithmetic on `solveRec(h-1)` and `solveRec(h-2)`.**
