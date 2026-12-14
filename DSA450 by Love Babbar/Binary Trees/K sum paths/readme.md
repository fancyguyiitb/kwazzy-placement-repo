# K Sum Paths

## Problem

Given the root of a binary tree and an integer `k`, count the number of **downward paths** (a path from some node to one of its descendants, not necessarily starting at the root or ending at a leaf) whose values sum to exactly `k`.

Example:

```text
      1
     / \
    2   3  , k = 3
→ count = 2
  (path "3" alone = 3; path "1 -> 2" = 3)
```

---

## Intuition

Maintain the chain of values from the root down to the current node (`path`) via backtracking as DFS descends and returns. Every downward path **ending at the current node** is exactly some *suffix* of this chain — starting at the current node itself, or at its parent, grandparent, etc., up to the root. Walking backward through `path` from the end, accumulating a running sum, checks every one of those suffixes in one pass, counting any that hit exactly `k`.

---

## Approach

**`solve(root, k, path, ans)`**:

1. Base case: `root == nullptr` → return.
2. Push `root->data` onto `path`.
3. Walk `path` backward from its last element, accumulating `sum`. Each step extends the suffix one node further back (toward the root). Every time `sum == k`, increment `ans` — this counts a downward path ending at the current node.
4. Recurse into `root->left` and `root->right`.
5. **Backtrack:** pop `root->data` off `path` before returning, so it doesn't leak into paths considered for sibling subtrees.

**`countAllPaths(root, k)`** just kicks off `solve` with an empty `path` and `ans = 0`.

---

## Code

```cpp
class Solution {
  public:
    // Counts downward-only paths (parent -> ... -> descendant, not necessarily starting at root
    // or ending at a leaf) whose sum equals k. `path` holds the root-to-current-node chain of
    // values, maintained with backtracking (push on entry, pop on exit) as DFS descends/returns.
    int countAllPaths(Node *root, int k) {
        vector<int> path;
        int ans = 0;
        solve(root, k, path, ans);
        return ans;
    }

    void solve(Node* root, int k, vector<int> &path, int &ans) {
        if(!root)
            return;

        path.push_back(root->data);

        // every downward path ENDING at the current node corresponds to some suffix of `path`
        // (starting at some ancestor, or at `root` itself, and ending here). Walking backward
        // from the end and accumulating `sum` checks every one of those suffixes in O(depth)
        // time, counting any that sum to exactly k.
        for(int i = path.size() - 1, sum = 0; i >= 0; --i) {
            sum += path[i];
            if(sum == k)
                ++ans;
        }

        //recursively call for left and right subtrees
        solve(root->left, k, path, ans);
        solve(root->right, k, path, ans);

        //backtrack: remove this node before returning to the parent, so siblings' paths don't see it
        path.pop_back();
    }
};
```

---

## Example

Consider `k = 3` on:

```text
      1
     / \
    2   3
```

```text
solve(1): path=[1]
  suffixes ending at 1: [1] -> sum=1, != 3
  recurse left:

  solve(2): path=[1,2]
    suffixes ending at 2: [2] -> sum=2, != 3
                           [1,2] -> sum=1+2=3 == k -> ans=1
    no children -> pop -> path=[1]

  recurse right:

  solve(3): path=[1,3]
    suffixes ending at 3: [3] -> sum=3 == k -> ans=2
                           [1,3] -> sum=1+3=4, != 3
    no children -> pop -> path=[1]

  pop -> path=[]
```

`countAllPaths(root, 3)` returns **2** — the paths `"2 <- 1"` (i.e. `1->2`, sum `3`) and `"3"` alone (sum `3`).

---

## Complexity

- **Time:** `O(n * h)` — at each of the `n` nodes, checking all suffixes costs up to `O(h)` where `h` is the current depth.
- **Space:** `O(h)` for the `path` vector and recursion stack.

---

## Pattern to Remember

```text
solve(node, k, path, &ans):
  node == null: return
  path.push(node.data)
  sum = 0
  for i from path.size()-1 down to 0:
    sum += path[i]
    if sum == k: ans++
  solve(node.left, k, path, ans)
  solve(node.right, k, path, ans)
  path.pop()   (backtrack)
```

### Key Idea

> **Any "count downward paths with some property" problem can be solved by maintaining the root-to-current-node chain with backtracking, then checking every SUFFIX of that chain at each node — since a downward path ending at the current node is, by definition, exactly one of those suffixes, and there's no need to separately enumerate "paths starting at each ancestor."**
