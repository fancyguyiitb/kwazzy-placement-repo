# Find All Duplicate Subtrees

## Problem

Given the root of a binary tree, return **one representative node** for every subtree that appears more than once anywhere in the tree (same structure, same values) — including single-node (leaf) duplicates.

Example:

```text
        1
       / \
      2   4
     /   /
    4   2
       /
      4
→ duplicates: one node for the "4" leaf structure, one node for the "2(left=4)" structure
```

Cross-references [Duplicate Subtree Check](../Duplicate%20Subtree%20Check/readme.md) — same serialization technique, but that variant only flags duplicates of `>= 2` nodes; this one (matching LeetCode 652) also counts repeated single-leaf values.

---

## Intuition

Same core idea as detecting *whether* a duplicate exists: serialize every subtree (structure + values) into a string via a post-order pass, and use a hashmap to count how many times each serialization has been seen. The only difference from the "check" variant is scope — here, **every** subtree counts toward duplication, including leaves, and instead of a single boolean the goal is to collect one representative node per distinct duplicated structure.

---

## Approach

**`solve(ans, freq, root)`** returns the serialization of the subtree rooted at `root`:

1. Base case: `root == nullptr` → `"#"` (null marker, same role as in the "check" variant).
2. Recursively get `left = solve(..., root->left)`, `right = solve(..., root->right)`.
3. Build `curr = to_string(root->data) + "," + left + "," + right`.
4. Increment `freq[curr]`. If it **just became 2** (the second time this exact serialization has been seen), push `root` onto `ans` — this is the key trick that ensures each duplicated structure contributes exactly **one** representative: later repeats of the same structure bump `freq[curr]` to 3, 4, ... which never equals 2 again, so they're silently skipped.
5. Return `curr`.

**`printAllDups(root)`** just kicks off `solve` with empty containers and returns `ans`.

---

## Code

```cpp
class Solution {
  public:
    // Unlike "Duplicate Subtree Check" (which ignores single-node/leaf duplicates), THIS variant
    // counts a repeated leaf value as a duplicate too — matching LeetCode 652's definition, where
    // "same structure, same values" applies even to single-node subtrees.
    vector<Node*> printAllDups(Node* root) {
        // serialise all BTs and store in hashmap
        vector<Node*> ans;
        unordered_map<string, int> freq;
        solve(ans, freq, root);
        return ans;
        
    }
    
    // Post-order: serialize each subtree (structure + values) into a string, and collect exactly
    // ONE representative node per serialization the moment its count first reaches 2 — later
    // occurrences of the same serialization increment freq further but are correctly skipped
    // (freq[curr] becomes 3, 4, ... which never equals 2 again), so each distinct duplicated
    // subtree appears in `ans` exactly once regardless of how many times it actually repeats.
    string solve(vector<Node*> &ans, unordered_map<string, int> &freq, Node* root) {
        if(!root)
            return "#";
            
        //left and right recusive calls
        string left = solve(ans, freq, root->left);
        string right = solve(ans, freq, root->right);
        //we use to_string function to convert int to string, must use commas to uniquely show a BT
        string curr = to_string(root->data) + "," + left + "," + right;
        
        freq[curr]++;
        if(freq[curr] == 2)
            ans.push_back(root);
            
        return curr;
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
     /   /
    4   2
       /
      4
```

```text
solve(4, under first 2): curr="4,#,#" -> freq["4,#,#"]=1 -> return "4,#,#"
solve(2, first occurrence, left child of root): left="4,#,#", right="#"
  curr="2,4,#,#,#" -> freq=1 -> return

solve(4, nested under second 2): curr="4,#,#" -> freq["4,#,#"] becomes 2
  -> THIS node (the nested 4) is pushed to ans (representative of the "4" leaf duplicate)
solve(2, second occurrence, under node 3): left="4,#,#", right="#"
  curr="2,4,#,#,#" -> freq becomes 2
  -> THIS node is pushed to ans (representative of the "2(4)" subtree duplicate)

solve(3): left="2,4,#,#,#", right="#"
  curr="3,2,4,#,#,#,#" -> freq=1 -> return

solve(1): left="2,4,#,#,#", right="3,2,4,#,#,#,#"
  curr unique, freq=1 -> return
```

`printAllDups(root)` returns **2 nodes**: one representative `4` leaf, and one representative `2` subtree (with its own `4` child) — matching the two distinct duplicated structures in this tree.

---

## Complexity

- **Time:** `O(n * h)` worst case — building each subtree's serialization by string concatenation can cost up to `O(h)` per node; typically close to `O(n)` via hashmap lookups. (A hash of the serialization instead of the raw string guarantees `O(n)`.)
- **Space:** `O(n)` for the hashmap and serialization strings, plus `O(h)` recursion stack.

---

## Pattern to Remember

```text
solve(node):
  node == null: return "#"
  left = solve(node.left); right = solve(node.right)
  curr = node.data + "," + left + "," + right
  freq[curr]++
  if freq[curr] == 2: ans.push(node)   (exactly ONE representative per duplicated structure)
  return curr
```

### Key Idea

> **Checking `freq[curr] == 2` rather than `freq[curr] >= 2` is the trick that turns "count every occurrence" into "collect exactly one representative per distinct duplicate" — the equality check only fires on the transition from 1 to 2, so a structure repeated 5 times still contributes just a single node to the answer.**
