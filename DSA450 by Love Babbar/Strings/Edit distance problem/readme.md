# Edit Distance (Levenshtein Distance)

## Problem

Given two strings `s1` and `s2`, find the minimum number of **single-character operations** (insert, delete, replace) needed to transform `s1` into `s2`.

Examples:

```text
s1 = "horse", s2 = "ros" → 3   (horse -> rorse -> rose -> ros)
s1 = "ab",    s2 = "ba" → 2   (e.g. replace both characters)
```

---

## Intuition

Walk both strings with two pointers `i` (into `s1`) and `j` (into `s2`). If the current characters match, no operation is needed there — just advance both pointers. If they differ, one of three single-character edits must happen, and each corresponds to a specific pointer movement:

- **Insert** the character `s2[j]` into `s1` at this position: `s1` doesn't advance (its current character is still waiting to be matched), but `s2`'s pointer does (`j+1`) — the inserted character is now "used up."
- **Delete** the character `s1[i]`: `s1`'s pointer advances (`i+1`), `s2`'s doesn't (nothing consumed from `s2` yet).
- **Replace** `s1[i]` with `s2[j]`: both pointers advance (`i+1`, `j+1`) — this position is now resolved on both sides.

Try all three and take whichever leads to the fewest total operations.

---

## Approach

**`solveRec(i, j, s1, s2)`** returns the edit distance between `s1[i..]` and `s2[j..]`:

1. **Base case — `s1` exhausted** (`i == s1.length()`): every remaining character of `s2` must be inserted → `s2.length() - j`.
2. **Base case — `s2` exhausted** (`j == s2.length()`): every remaining character of `s1` must be deleted → `s1.length() - i`.
3. **Characters match** (`s1[i] == s2[j]`): no operation needed here — `solveRec(i+1, j+1, s1, s2)`.
4. **Characters differ**: try all three edits and take the minimum:
   - `insert = 1 + solveRec(i, j+1, s1, s2)`
   - `delete = 1 + solveRec(i+1, j, s1, s2)`
   - `replace = 1 + solveRec(i+1, j+1, s1, s2)`

This file only implements the plain (unmemoized) recursion, so the same `(i, j)` state can be recomputed many times via different paths — adding a `dp[i][j]` memo table (or a bottom-up tabulation) would bring this down from exponential time to `O(n*m)`, the same way the sibling LCS-family problems in this repo do.

---

## Code

```cpp
class Solution {
  public:
    int editDistance(string& s1, string& s2) {
        return solveRec(0, 0, s1, s2);
    }

    // solveRec(i, j) = min operations to convert s1[i..] into s2[j..]. This is the plain
    // (unmemoized) brute-force recursion — every state (i, j) can be reached via multiple paths, so
    // without caching this is exponential; adding a dp[i][j] memo table would bring it down to
    // O(n*m), the same way the sibling LCS-style problems in this repo do.
    int solveRec(int i, int j, string &s1, string &s2) {
        // s1 fully consumed: every remaining character of s2 must be INSERTED
        if(i == s1.length())
            return s2.length() - j;

        // s2 fully consumed: every remaining character of s1 must be DELETED
        if(j == s2.length())
            return s1.length() - i;

        // characters already match: no operation needed here, just advance both pointers
        if(s1[i] == s2[j])
            return solveRec(i + 1, j + 1, s1, s2);

        // characters differ: try all 3 single-character edit operations and take the cheapest
        int insert = 1 + solveRec(i, j + 1, s1, s2);      // insert s2[j] into s1 (advance only j)
        int del = 1 + solveRec(i + 1, j, s1, s2);         // delete s1[i] (advance only i)
        int replace = 1 + solveRec(i + 1, j + 1, s1, s2); // replace s1[i] with s2[j] (advance both)
        
        return min(insert, min(del, replace));
    }
};
```

---

## Example

Consider `s1 = "ab"`, `s2 = "ba"` (expected edit distance `2`):

```text
solveRec(0,0): s1[0]='a', s2[0]='b' -> mismatch
  insert = 1 + solveRec(0,1)
    solveRec(0,1): s1[0]='a', s2[1]='a' -> match -> solveRec(1,2)
      solveRec(1,2): j==s2.length()(2) -> return s1.length()-i = 2-1 = 1
    solveRec(0,1) = 1
  insert = 1 + 1 = 2

  del = 1 + solveRec(1,0)
    solveRec(1,0): s1[1]='b', s2[0]='b' -> match -> solveRec(2,1)
      solveRec(2,1): i==s1.length()(2) -> return s2.length()-j = 2-1 = 1
    solveRec(1,0) = 1
  del = 1 + 1 = 2

  replace = 1 + solveRec(1,1)
    solveRec(1,1): s1[1]='b', s2[1]='a' -> mismatch
      insert2 = 1 + solveRec(1,2) = 1 + 1 = 2
      del2    = 1 + solveRec(2,1) = 1 + 1 = 2
      replace2= 1 + solveRec(2,2)
        solveRec(2,2): i==s1.length()(2) -> return s2.length()-j = 2-2 = 0
      replace2 = 1 + 0 = 1
      solveRec(1,1) = min(2,2,1) = 1
  replace = 1 + 1 = 2

solveRec(0,0) = min(2, 2, 2) = 2
```

`editDistance("ab", "ba")` returns **2**.

---

## Complexity

- **Time:** exponential (roughly `O(3^max(n,m))` worst case) for this plain recursive version, since overlapping subproblems aren't cached; memoizing on `(i, j)` would bring it to `O(n*m)`.
- **Space:** `O(max(n,m))` recursion depth for the plain version; `O(n*m)` if a memo table is added.

---

## Pattern to Remember

```text
solveRec(i, j):
  i == len(s1): return len(s2) - j     (insert the rest of s2)
  j == len(s2): return len(s1) - i     (delete the rest of s1)
  s1[i] == s2[j]: return solveRec(i+1, j+1)   (free — no edit needed)
  else: 1 + min(
    solveRec(i, j+1),      // insert
    solveRec(i+1, j),      // delete
    solveRec(i+1, j+1)     // replace
  )
```

### Key Idea

> **Each of the three edit operations maps to a distinct, easy-to-remember pointer movement — insert advances only the target string's pointer, delete advances only the source string's pointer, and replace advances both — which is what makes the recursive structure directly mirror the physical meaning of each operation.**
