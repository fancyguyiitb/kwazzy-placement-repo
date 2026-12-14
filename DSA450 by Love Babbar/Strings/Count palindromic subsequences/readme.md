# Count Palindromic Subsequences

## Problem

Given a string `s`, count the number of **palindromic subsequences** in it — where two different sets of indices that happen to spell out the same string are each counted separately (this counts subsequences *by position*, not distinct palindrome *values*).

Examples:

```text
s = "aab" → 4   (the subsequences "a" (index 0), "a" (index 1), "b" (index 2), "aa" (indices 0,1))
```

---

## Intuition

Define `solveRec(i, j)` as the number of palindromic subsequences within `s[i..j]`. Two cases:

- **`s[i] == s[j]`**: every palindromic subsequence of `s[i+1..j]` and every one of `s[i..j-1]` is still valid here, but there's more — every palindromic subsequence of the *inner* range `s[i+1..j-1]` can now be **wrapped** with `s[i]` and `s[j]` on both ends to form a *new*, longer palindrome, and the 2-character palindrome `s[i]s[j]` itself is also new. Working through the counting, all of that extra contribution reduces to exactly `dp[i+1][j] + dp[i][j-1] + 1`.
- **`s[i] != s[j]`**: no new palindrome can span both ends, so the answer is just "everything from the left sub-range plus everything from the right sub-range" — but both `dp[i+1][j]` and `dp[i][j-1]` independently already include every subsequence of the *shared* inner range `s[i+1..j-1]`, so that overlap must be subtracted back out once: `dp[i+1][j] + dp[i][j-1] - dp[i+1][j-1]`.

---

## Approach

**`solveRec(s, i, j)`:**

1. Base case: `i > j` (empty range) → `0`.
2. Base case: `i == j` (single character) → `1` (a single character is trivially its own palindromic subsequence).
3. If `s[i] == s[j]`: `1 + solveRec(i+1, j) + solveRec(i, j-1)`.
4. Otherwise: `solveRec(i+1, j) + solveRec(i, j-1) - solveRec(i+1, j-1)`.

This file only implements the **plain recursive** version — the same `(i, j)` range gets recomputed many times via different call paths, so without a `dp[i][j]` memo table this is exponential. Adding memoization (or a bottom-up tabulation, filling by increasing range length) would bring it down to `O(n^2)`.

---

## Code

```cpp
class Solution {
public:
    // Counts palindromic SUBSEQUENCES BY POSITION (i.e. two different index selections that happen
    // to spell the same string both count separately) — not the count of distinct palindrome
    // VALUES. This file only implements the plain (unmemoized) recursion; the same (i, j) range can
    // be reached via multiple call paths, so without a dp[i][j] cache this is exponential.
    int countPS(string &s) {
        return solveRec(s, 0, s.size() - 1);
    }

    // solveRec(i, j) = number of palindromic subsequences within s[i..j]
    int solveRec(string &s, int i, int j) {
        if (i > j) return 0; // empty range: no subsequences at all
        if (i == j) return 1; // single character: itself is the only (trivially palindromic) subsequence
        // If the characters at the ends are the same, we can form a new palindrome by including them.
        // We also add the palindromes formed by the remaining substring.
        if (s[i] == s[j]) {
            // dp[i+1][j] and dp[i][j-1] independently already count every palindromic subsequence
            // that doesn't use BOTH end characters; the "+1" additionally accounts for wrapping
            // s[i] and s[j] around every palindromic subsequence of the inner range s[i+1..j-1]
            // (dp[i+1][j-1] many of them) PLUS the 2-character palindrome "s[i]s[j]" itself — that
            // combined count works out to exactly +1 extra beyond what dp[i+1][j]+dp[i][j-1] already
            // includes, because dp[i+1][j] and dp[i][j-1] both separately already contain every
            // subsequence of the inner range s[i+1..j-1]
            return 1 + solveRec(s, i + 1, j) + solveRec(s, i, j - 1); // Include both characters
        } else {
            // dp[i+1][j] and dp[i][j-1] both count every subsequence of the shared inner range
            // s[i+1..j-1], so simply adding them double-counts that overlap — subtract it back out
            return solveRec(s, i + 1, j) + solveRec(s, i, j - 1) - solveRec(s, i + 1, j - 1); // Exclude both characters and avoid double counting
        }
    }
};
```

---

## Example

Consider `s = "aab"` (`n = 3`, expected answer `4`):

```text
solveRec(0,2): s[0]='a', s[2]='b' -> mismatch
  = solveRec(1,2) + solveRec(0,1) - solveRec(1,1)

  solveRec(1,2): s[1]='a', s[2]='b' -> mismatch
    = solveRec(2,2) + solveRec(1,1) - solveRec(2,1)
    solveRec(2,2) = 1 (base case, i==j)
    solveRec(1,1) = 1 (base case, i==j)
    solveRec(2,1) = 0 (base case, i>j)
    = 1 + 1 - 0 = 2

  solveRec(0,1): s[0]='a', s[1]='a' -> match
    = 1 + solveRec(1,1) + solveRec(0,0)
    solveRec(1,1) = 1, solveRec(0,0) = 1
    = 1 + 1 + 1 = 3

  solveRec(1,1) = 1

solveRec(0,2) = 2 + 3 - 1 = 4
```

`countPS("aab")` returns **4** — matching the palindromic subsequences `"a"`(idx 0), `"a"`(idx 1), `"b"`(idx 2), and `"aa"`(idx 0,1).

---

## Complexity

- **Time:** exponential for this plain recursive version (heavy overlap between subproblems, no caching); would be `O(n^2)` with memoization on `(i, j)`.
- **Space:** `O(n)` recursion depth for the plain version.

---

## Pattern to Remember

```text
solveRec(i, j):
  i > j: 0
  i == j: 1
  s[i] == s[j]: 1 + solveRec(i+1, j) + solveRec(i, j-1)
  s[i] != s[j]: solveRec(i+1, j) + solveRec(i, j-1) - solveRec(i+1, j-1)
```

### Key Idea

> **Whenever two overlapping sub-ranges (`[i+1,j]` and `[i,j-1]`) both independently include a shared inner range (`[i+1,j-1]`), naively adding their counts double-counts that shared portion — subtracting it back out (inclusion-exclusion) is the standard fix, and it's exactly what turns "add both halves" into the correct total.**
