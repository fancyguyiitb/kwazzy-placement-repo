# Longest Common Subsequence

## Problem

Given two strings `s1` and `s2`, find the length of their **longest common subsequence** — a sequence of characters that appears in both strings in the same relative order, but not necessarily contiguously.

Examples:

```text
s1 = "abcde", s2 = "ace" → 3   ("ace")
s1 = "abc",   s2 = "abc" → 3   (identical strings)
s1 = "abc",   s2 = "def" → 0   (nothing in common)
```

---

## Intuition

Walk both strings with two pointers `i` and `j`. If the current characters match (`s1[i] == s2[j]`), that character is definitely part of *some* optimal LCS — take it, and advance both pointers. If they don't match, the LCS must skip a character from one string or the other, so try both options (advance `i` alone, or advance `j` alone) and take whichever gives the longer result.

---

## Approach

**Recursive brute force — `solveRec(i, j, s1, s2)`:** returns the LCS length of the suffixes `s1[i..]` and `s2[j..]`.

1. Base case: `i >= s1.size() || j >= s2.size()` (either string exhausted) → `0`.
2. If `s1[i] == s2[j]`: `1 + solveRec(i+1, j+1, s1, s2)` — take the matching character, advance both.
3. Otherwise: `max(solveRec(i+1, j, ...), solveRec(i, j+1, ...))` — try skipping a character from either string.

**Memoization — `solveMem(i, j, s1, s2, dp)`:** same recursion, caching `dp[i][j]`.

**Tabulation — `solveTab(s1, s2)`:**

1. `dp[i][j]` = LCS length of `s1[i..]` and `s2[j..]`. The table is sized `(n+1) x (m+1)`, with the extra row/column left at their default `0` — serving as the "ran out of characters" base case for `i == n` or `j == m`.
2. Fill bottom-up, `i` from `n-1` down to `0`, `j` from `m-1` down to `0`:
   - If `s1[i] == s2[j]`: `dp[i][j] = 1 + dp[i+1][j+1]`.
   - Else: `dp[i][j] = max(dp[i+1][j], dp[i][j+1])`.
3. Return `dp[0][0]`.

**Space-optimized tabulation — `solveSpaceOptimized(s1, s2)`:**

Since row `i` only ever reads row `i+1`, two 1D arrays (`next` = row `i+1`, `curr` = row being built) replace the full 2D table, with `next = curr` after each `i` pass.

---

## Code

```cpp
class Solution {
    public:
      int lcs(string &s1, string &s2) {
          return solveSpaceOptimized(s1, s2);
      }

      int solveSpaceOptimized(string &s1, string &s2) {
        int n = s1.size();
        int m = s2.size();
        vector<int> curr(m + 1, 0);
        vector<int> next(m + 1, 0);

        for(int i = n - 1; i >= 0; i--) {
          for(int j = m - 1; j >= 0; j--) {
              if(s1[i] == s2[j]) {
                  curr[j] = 1 + next[j + 1];
              }
              else {
                  curr[j] = max(
                      next[j],
                      curr[j + 1]
                  );
              }
          }
          next = curr;
        }

        return next[0];
    }

      // dp[i][j] = length of the LCS of s1[i..] and s2[j..]; the extra row/column (size n+1, m+1)
      // stays 0 and serves as the "ran out of characters" base case for i==n or j==m
      int solveTab(string &s1, string &s2) {
          int n = s1.size();
          int m = s2.size();
          vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

          for(int i = n - 1; i >= 0; i--) {
            for(int j = m - 1; j >= 0; j--) {
                if(s1[i] == s2[j]) {
                    dp[i][j] = 1 + dp[i + 1][j + 1];
                }
                else {
                    dp[i][j] = max(
                        dp[i + 1][j],
                        dp[i][j + 1]
                    );
                }
            }
          }

          return dp[0][0];
      }

      int solveMem(int i, int j, string &s1, string &s2, vector<vector<int>> &dp) {
        if(i >= s1.size() || j >= s2.size())
            return 0;

        if(dp[i][j] != -1)
            return dp[i][j];

        //current character matches in both, so move both pointers and add 1 to answer  
        if(s1[i] == s2[j]) {
            return dp[i][j] = 1 + solveMem(i + 1, j + 1, s1, s2, dp);
        }

        //else, we either move i and keep j same and vice-versa
        return dp[i][j] = max(solveMem(i + 1, j, s1, s2, dp), solveMem(i, j + 1, s1, s2, dp));

      }

      // solveRec(i, j) = length of the LCS of the suffixes s1[i..] and s2[j..]
      int solveRec(int i, int j, string &s1, string &s2) {
          if(i >= s1.size() || j >= s2.size())
              return 0;

          //current character matches in both, so move both pointers and add 1 to answer  
          if(s1[i] == s2[j]) {
              return 1 + solveRec(i + 1, j + 1, s1, s2);
          }

          //else, we either move i and keep j same and vice-versa
          return max(solveRec(i + 1, j, s1, s2), solveRec(i, j + 1, s1, s2));
      }
  };
```

---

## Example

Consider `s1 = "abcde"`, `s2 = "ace"` (`n=5, m=3`, expected LCS length `3`, `"ace"`), traced via `solveTab`:

```text
Base row/col (dp[5][*] and dp[*][3]) = all 0

i=4('e'): j=2('e') match -> dp[4][2]=1+dp[5][3]=1
          j=1('c') no match -> dp[4][1]=max(dp[5][1]=0,dp[4][2]=1)=1
          j=0('a') no match -> dp[4][0]=max(dp[5][0]=0,dp[4][1]=1)=1

i=3('d'): j=2 no match -> dp[3][2]=max(dp[4][2]=1,dp[3][3]=0)=1
          j=1 no match -> dp[3][1]=max(dp[4][1]=1,dp[3][2]=1)=1
          j=0 no match -> dp[3][0]=max(dp[4][0]=1,dp[3][1]=1)=1

i=2('c'): j=2 no match -> dp[2][2]=max(dp[3][2]=1,dp[2][3]=0)=1
          j=1('c') match -> dp[2][1]=1+dp[3][2]=1+1=2
          j=0 no match -> dp[2][0]=max(dp[3][0]=1,dp[2][1]=2)=2

i=1('b'): j=2 no match -> dp[1][2]=max(dp[2][2]=1,dp[1][3]=0)=1
          j=1 no match -> dp[1][1]=max(dp[2][1]=2,dp[1][2]=1)=2
          j=0 no match -> dp[1][0]=max(dp[2][0]=2,dp[1][1]=2)=2

i=0('a'): j=2 no match -> dp[0][2]=max(dp[1][2]=1,dp[0][3]=0)=1
          j=1 no match -> dp[0][1]=max(dp[1][1]=2,dp[0][2]=1)=2
          j=0('a') match -> dp[0][0]=1+dp[1][1]=1+2=3
```

`dp[0][0] = 3` → LCS length is **3** (`"ace"`).

---

## Complexity

- **Time:** `O(n*m)` — every state `(i,j)` computed once, `O(1)` work per cell.
- **Space:** `O(n*m)` for `solveTab`'s full table; `O(m)` for `solveSpaceOptimized`'s two rolling 1D arrays.

---

## Pattern to Remember

```text
dp[i][j] = LCS length of s1[i..] and s2[j..]
  s1[i] == s2[j] -> 1 + dp[i+1][j+1]
  else           -> max(dp[i+1][j], dp[i][j+1])
```

### Key Idea

> **A matching character is always worth taking greedily in the recursion (it can never hurt to include a common character when both pointers agree), while a mismatch forces a genuine branch — try skipping from either side and let the DP pick whichever skip leads to the longer subsequence.**
