# Print All Subsequences of a String (Power Set)

Given a string `s`, return **all** of its subsequences in lexicographic (sorted) order. A subsequence keeps the characters' original order but may skip any of them:
```
s = "abc"  →  "", "a", "ab", "abc", "ac", "b", "bc", "c"
```
A string of length `n` has **2ⁿ** subsequences, one for each subset of positions.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<string> powerSet(string &s)` | Entry point. Collects every subsequence using `solveRec`, then sorts them. |
| `void solveRec(string &s, int i, string curr, vector<string> &ans)` | Decides for character `i` whether to pick it or not. `curr` holds the characters picked so far. |

## Approach: pick / not pick

At each index `i` there are two choices:
1. **Pick** `s[i]`: recurse with `curr + s[i]`
2. **Don't pick** `s[i]`: recurse with `curr` unchanged

Once all `n` characters have been decided (`i == s.size()`), `curr` is one complete subsequence, so push it.

This forms a binary tree of depth `n` with `2ⁿ` leaves, where each leaf is one subsequence. The recursion produces them in "pick-first" order (`abc, ab, ac, a, bc, b, c, ""`), so the entry point `sort`s them into lexicographic order.

## Recursion tree for `"abc"`

```
                          i=0, ""
                 pick a /        \ skip a
               i=1,"a"            i=1,""
          pick b /    \ skip     pick b /   \ skip
        i=2,"ab"    i=2,"a"     i=2,"b"    i=2,""
        /    \      /    \      /    \      /    \
     "abc"  "ab"  "ac"  "a"  "bc"   "b"   "c"    ""      ← leaves (i == 3)
```
Collected: `abc, ab, ac, a, bc, b, c, ""`
After sorting: **`"", a, ab, abc, ac, b, bc, c`**

## Complexity
- **Time:**
  - building: 2ⁿ leaves, and copying a string of length up to `n` at each step → O(n · 2ⁿ)
  - sorting: 2ⁿ strings × log(2ⁿ) = `n` comparison levels × O(n) per string comparison → O(n² · 2ⁿ)
- **Space:** O(n) recursion depth, plus O(n · 2ⁿ) for the output itself

This can't be done in less than exponential time, because the output alone has 2ⁿ strings.

## Bug fix (history)
The original recursion cut the string down on every call:
```cpp
void solveRec(string &s, string curr, vector<string> &ans) {
    if(s.empty()) { ... }
    solveRec(s.substr(1), curr + s[0], ans);   // compile error
    solveRec(s.substr(1), curr, ans);
}
```
`s.substr(1)` returns a **temporary** string (an rvalue), and C++ doesn't allow binding a temporary to a **non-const** reference `string &s`:
```
error: cannot bind non-const lvalue reference of type 'std::string&' to an rvalue of type 'std::string'
```
Two possible fixes:
- make the parameter `const string &s` or `string s` (it compiles, but still copies O(n) characters on every call)
- **pass an index `i` instead** (used here): the original string is never copied, and moving to the next character is just `i + 1`

## Notes
- **The empty subsequence `""` is included** (2ⁿ results in total). Some versions of this problem (e.g. GFG's "Power Set" variant that returns only non-empty strings) exclude it and expect `2ⁿ − 1` results. For those, either skip the push when `curr` is empty, or erase `ans[0]` after sorting (after sorting, `""` always comes first).
- **Duplicates are kept.** `"aa"` gives `"", "a", "a", "aa"`, because the two `a`s are at different positions. If you need unique subsequences, collect them into a `set<string>`, or sort the characters first and skip equal characters at the same recursion level.
- **Iterative alternative (bitmask):** for `mask` from `0` to `2ⁿ − 1`, include `s[j]` if bit `j` of `mask` is set. That's the same O(n · 2ⁿ) with no recursion.

## Tests
Compiled with `-Wall` and checked:

| input | count | output (sorted) |
|---|---|---|
| `"abc"` | 8 | `"" a ab abc ac b bc c` |
| `"aa"` | 4 | `"" a a aa` |
| `"a"` | 2 | `"" a` |
| `""` | 1 | `""` |
