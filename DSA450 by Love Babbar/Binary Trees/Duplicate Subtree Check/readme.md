# Duplicate Subtree Check

## Problem

Given the root of a binary tree, determine whether it contains two structurally identical subtrees with identical values, where the duplicated subtree has **at least 2 nodes** (a single repeated leaf value doesn't count — e.g., two unrelated leaf nodes that both happen to hold `5` are not a "duplicate subtree").

Example:

```text
        1
       / \
      2   3
     / \   \
    4   5   2
           / \
          4   5
→ true   (the subtree "2(4,5)" appears twice — once as the tree's left child, once nested under 3's right child)
```

---

## Intuition

Two subtrees are duplicates exactly when they **serialize to the same string** — encoding each subtree's structure (including where children are missing) and values into a string means identical subtrees always produce identical strings, and different subtrees (different shape or different values) always produce different strings. Doing this bottom-up (post-order) lets each subtree's serialization be built directly from its children's already-computed serializations, and a hashmap tracks how many times each serialization has been seen — a second occurrence means a duplicate was just found.

---

## Approach

**`solve(root, mp, ans)`** returns the serialization of the subtree rooted at `root`:

1. Base case: `root == nullptr` → `"#"` — a null marker. This is what makes the serialization unambiguous: a missing child always encodes the same way, distinguishing "no left child" from "recurse into an actual left subtree".
2. Recursively get `leftAns = solve(root->left, ...)` and `rightAns = solve(root->right, ...)`.
3. Build `curr = leftAns + "," + rightAns + "," + to_string(root->data)` — a string that uniquely encodes this entire subtree's shape and values.
4. Only if `root` has at least one child (i.e. this subtree has `>= 2` nodes): increment `mp[curr]`, and if it just became `2`, a duplicate has been found — set `ans = true`.
5. Return `curr` to the parent.

**`dupSub(root)`** just kicks off `solve` with an empty map and `ans = false`, then returns `ans`.

---

## Code

```cpp
class Solution {
  public:
    // Post-order: serialize every subtree into a unique string (structure + values), and use a
    // hashmap to spot when the same serialization appears more than once — that means two
    // structurally-identical subtrees with identical values exist somewhere in the tree.
    bool dupSub(Node* root) {
        unordered_map<string, int> mp;
        bool ans = false;
        solve(root, mp, ans);
        return ans;
    }

    string solve(Node* root, unordered_map<string, int> &mp, bool &ans) {
        if(!root)
            return "#"; // null marker — this is what lets leftAns/rightAns unambiguously encode
                         // "no child here" vs. recursing into an actual subtree's serialization

        string leftAns = solve(root->left, mp, ans);
        string rightAns = solve(root->right, mp, ans);

        string curr = leftAns + "," + rightAns + "," + to_string(root->data); //unique serialization of the subtree rooted at `root`

        //we only want to mark duplicates for size >= 2 (a single repeated leaf value, e.g. two
        //separate leaf nodes both holding 5, isn't considered a "duplicate subtree")
        if(root->left || root->right) {
            mp[curr]++;
            if(mp[curr] == 2) // only mark as duplicate the second time we see
                ans = true;
        }

        return curr; // return the serialization of the current subtree to the parent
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
     / \   \
    4   5   2
           / \
          4   5
```

```text
solve(4, leftmost leaf under first 2): leftAns=solve(null)="#", rightAns="#"
  curr = "#,#,4" -> no children -> don't record in map -> return "#,#,4"
solve(5, under first 2): similarly -> return "#,#,5"

solve(2, first occurrence): leftAns="#,#,4", rightAns="#,#,5"
  curr = "#,#,4,#,#,5,2" -> has children -> mp[curr]=1 -> return curr

solve(4, under third node's right-2): returns "#,#,4" (same as before)
solve(5, under third node's right-2): returns "#,#,5" (same as before)

solve(2, second occurrence, nested under node 3): leftAns="#,#,4", rightAns="#,#,5"
  curr = "#,#,4,#,#,5,2"  <- IDENTICAL string to the first "2(4,5)" subtree
  has children -> mp[curr] becomes 2 -> ans = true!
```

`dupSub(root)` returns **true**.

---

## Complexity

- **Time:** `O(n * h)` in the worst case — building each subtree's serialization string by concatenation can take up to `O(h)` per node (string length grows with subtree size), though with short-circuiting via hash lookups this behaves close to `O(n)` in typical trees. (Using a hash of the serialization instead of the raw string would guarantee `O(n)`.)
- **Space:** `O(n)` for the hashmap and the serialization strings, plus `O(h)` recursion stack.

---

## Pattern to Remember

```text
solve(node):
  node == null: return "#"
  left = solve(node.left); right = solve(node.right)
  curr = left + "," + right + "," + node.data
  if node has at least one child:
    mp[curr]++
    if mp[curr] == 2: found a duplicate subtree
  return curr
```

### Key Idea

> **"Are two subtrees identical" reduces to "do their serializations match" — encoding structure (via an explicit null marker) together with values into one string turns a tree-comparison problem into a simple hashmap frequency-counting problem, with the serialization itself built bottom-up for free during the same post-order pass that visits every node anyway.**
