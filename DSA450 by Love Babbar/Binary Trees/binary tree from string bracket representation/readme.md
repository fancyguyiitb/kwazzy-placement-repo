# Construct a Binary Tree from its Bracket-String Representation

## Problem

Given a string representing a binary tree in the format `value(leftSubtree)(rightSubtree)` — where either or both parenthesized groups may be omitted — reconstruct the actual binary tree.

Example:

```text
"4(2(3)(1))(6(5))"
→
        4
       / \
      2   6
     / \ /
    3  1 5
```

---

## Intuition

This is a straightforward recursive-descent parse: at each position, read the node's number, then check for **at most one** `(...)` group immediately after it (the left subtree), and then **at most one more** `(...)` group after that (the right subtree). Each `(...)` group's contents are parsed by recursively calling the same function — the string format is self-similar at every level.

---

## Approach

**`solve(s, idx)`** — parses one node (and its subtrees) starting at `s[idx]`, advancing `idx` (by reference) past everything it consumes:

1. Base case: `idx` out of bounds, or `s[idx] == ')'` → return `nullptr` (nothing to parse here, e.g. an explicitly empty `()` group).
2. Parse the number at `s[idx]` by reading consecutive digits.
3. Create `root` with that value.
4. If the next character is `(`: skip it, recursively parse `root->left = solve(s, idx)`, then skip the closing `)`.
5. If the (new) next character is `(`: skip it, recursively parse `root->right = solve(s, idx)`, then skip the closing `)`.
6. Return `root`.

**`treeFromString(s)`** just kicks off `solve(s, idx=0)`.

---

## Bug found and fixed

**Both child-parsing blocks were `while` loops instead of `if` statements.** A node has *at most one* `(...)` group for its left child, immediately followed by *at most one* separate `(...)` group for its right child — never two groups in a row for the same side. But with `while`, after consuming the left child's group, the loop immediately re-checked its condition and saw the **right** child's opening `(` right after — and mistakenly consumed that as a *second* "left" child, overwriting `root->left` and leaving `root->right` completely unset.

**Confirmed via a compiled test** on `"4(2(3)(1))(6(5))"`: the buggy version produced `root->left = 6` (the right child's value!) and `root->right = NULL` — the entire left subtree `"2(3)(1)"` was silently lost.

**Fix:** changed both `while` loops to `if` statements.

**Re-verified** after the fix: the same input now correctly produces `root->left = 2`, `root->right = 6`, with the full preorder `4 2 3 # # 1 # # 6 5 # # #`. Also re-tested a right-child-only case (`"1()(3)"`) and a single-node case (`"5"`) — both correct.

---

## Code

```cpp
class Solution {
  public:
    // Format: "value(leftSubtreeString)(rightSubtreeString)", where either or both of the
    // parenthesized groups may be omitted (a leaf is just its number, e.g. "5").
    Node *treeFromString(string &s) {
        if(s.size() == 0)
            return nullptr;

        int idx = 0;
        return solve(s, idx);
    }

    Node* solve(string &s, int &idx) {
        if(idx >= s.size() || s[idx] == ')')
            return nullptr;

        int num = 0;
        while(idx < s.size() && isdigit(s[idx])) {
            num  = num * 10 + (s[idx] - '0');
            idx++;
        }

        //create a new node with the parsed number
        Node* root = new Node(num);

        // BUG FIX: both of these were originally `while` loops instead of `if`. A node has AT
        // MOST one "(...)" group for its left child, immediately followed by at most one more
        // "(...)" group for its right child — never two groups in a row for the same side. Using
        // `while` here meant that after consuming the left child's "(...)" group, the loop
        // immediately re-checked the condition, saw the RIGHT child's "(" right afterward, and
        // mistakenly consumed that as a SECOND "left" child — overwriting root->left and leaving
        // root->right unset entirely. Confirmed via a compiled test on "4(2(3)(1))(6(5))": the
        // buggy version produced root->left=6 (the right child's value!) and root->right=NULL,
        // completely losing the actual left subtree "2(3)(1)".
        if(idx < s.size() && s[idx] == '(') {
            idx++; // skip the '('
            root->left = solve(s, idx); // recursively build the left subtree
            ++idx; // skip the ')'
        }

        if(idx < s.size() && s[idx] == '(') {
            idx++; // skip the '('
            root->right = solve(s, idx); // recursively build the right subtree
            ++idx; // skip the ')'
        }

        return root;
    }
};
```

---

## Example

Consider `s = "4(2(3)(1))(6(5))"`:

```text
solve(idx=0): parse "4" -> num=4, idx=1; root=Node(4)
  s[1]='(' -> skip -> idx=2
    solve(idx=2): parse "2" -> num=2, idx=3; root=Node(2)
      s[3]='(' -> skip -> idx=4
        solve(idx=4): parse "3" -> num=3, idx=5; no '(' follows (s[5]=')') -> return Node(3)
      idx=5, skip ')' -> idx=6
      s[6]='(' -> skip -> idx=7
        solve(idx=7): parse "1" -> num=1, idx=8; no '(' follows (s[8]=')') -> return Node(1)
      idx=8, skip ')' -> idx=9
      no more '(' at idx=9 (s[9]=')') -> return Node(2) with left=3, right=1
  idx=9, skip ')' -> idx=10
  s[10]='(' -> skip -> idx=11
    solve(idx=11): parse "6" -> num=6, idx=12; root=Node(6)
      s[12]='(' -> skip -> idx=13
        solve(idx=13): parse "5" -> num=5, idx=14; return Node(5)
      idx=14, skip ')' -> idx=15
      no more '(' -> return Node(6) with left=5
  idx=15, skip ')' -> idx=16
  no more '(' -> return Node(4) with left=2, right=6
```

Result: `4(left=2(left=3,right=1), right=6(left=5))` — matches the diagram above.

---

## Complexity

- **Time:** `O(n)` — each character of the string is consumed exactly once.
- **Space:** `O(h)` recursion stack, where `h` is the resulting tree's height.

---

## Pattern to Remember

```text
solve(s, &idx):
  if idx out of bounds or s[idx]==')': return null
  num = parse digits at s[idx], advancing idx
  root = Node(num)
  if s[idx]=='(':                      // at most ONE such check per side — use `if`, not `while`
    idx++; root.left = solve(s, idx); idx++   (skip '(' ... ')')
  if s[idx]=='(':
    idx++; root.right = solve(s, idx); idx++
  return root
```

### Key Idea

> **"At most one of X" must be parsed with `if`, not `while` — a `while` loop silently re-triggers on the next unrelated token that happens to match the same condition (here, the right child's `(` masquerading as a second left child), overwriting state that was already correctly set.**
