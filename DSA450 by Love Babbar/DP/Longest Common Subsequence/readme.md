# Longest Common Subsequence (LCS)

## Problem

Given two strings `s1` and `s2`, find the length of their **longest common subsequence** — the longest sequence of characters that appears in both strings **in the same relative order**, not necessarily contiguous.

Examples:

```text
s1 = "abcde", s2 = "ace" → 3   ("ace")
s1 = "abc",   s2 = "abc" → 3   ("abc")
s1 = "abc",   s2 = "def" → 0   (nothing in common)
```

---

## Intuition

Compare characters from the front (or back) of both strings, tracked with two pointers `i` (into `s1`) and `j` (into `s2`):

- If `s1[i] == s2[j]`, this character can be part of the LCS — take it, and both pointers must advance together (this exact matched pair can't be reused).
- If they differ, the LCS can't use both `s1[i]` and `s2[j]` as-is — try skipping one or the other (advance `i` alone, or `j` alone) and take whichever gives the longer result.

Two changing parameters (`i`, `j`) → classic 2D DP.

---

## Approach

**Recursive brute force — `solveRec(i, j, s1, s2)`:**

1. Base case: either pointer runs past its string's end → `0` (nothing left to match).
2. If `s1[i] == s2[j]` → `1 + solveRec(i+1, j+1, ...)` (consume both).
3. Else → `max(solveRec(i+1, j, ...), solveRec(i, j+1, ...))` (try skipping from either string).

**Memoization — `solveMem(i, j, s1, s2, dp)`:** same recursion, caching `dp[i][j]`.

**Tabulation — `solveTab(s1, s2)`:**

1. `dp[i][j]` = LCS length of `s1[i..n-1]` and `s2[j..m-1]`.
2. Base row/column implicitly `0` (array is zero-initialized) — matches the recursive base case.
3. Fill bottom-up, `i` from `n-1` down to `0`, `j` from `m-1` down to `0`:
   - Match: `dp[i][j] = 1 + dp[i+1][j+1]`.
   - No match: `dp[i][j] = max(dp[i+1][j], dp[i][j+1])`.
4. Return `dp[0][0]`.

**Space-optimized tabulation — `solveSpaceOptimized(s1, s2)`:**

Since `dp[i][j]` only ever depends on row `i+1` (`dp[i+1][j]`, `dp[i+1][j+1]`) and the **current** row `i` (`dp[i][j+1]`, filled left of it in the same pass), two 1D arrays suffice:

- `next` represents row `i+1` (the previously completed row).
- `curr` represents the row currently being filled, built right-to-left (`j` descending) so `curr[j+1]` is already computed when `curr[j]` needs it.
- After finishing a row, `next = curr` — `curr` becomes `next` for the following (lower) `i`.
- Final answer is `next[0]` after the loop (the last `curr` gets copied into `next` even on the final iteration).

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
                    curr[j] = max(next[j], curr[j + 1]);
                }
            }
            next = curr;
        }

        return next[0];
    }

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
                    dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]);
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

        // current character matches in both, so move both pointers and add 1 to answer
        if(s1[i] == s2[j]) {
            return dp[i][j] = 1 + solveMem(i + 1, j + 1, s1, s2, dp);
        }

        // else, we either move i and keep j same, or vice-versa
        return dp[i][j] = max(solveMem(i + 1, j, s1, s2, dp), solveMem(i, j + 1, s1, s2, dp));
    }

    int solveRec(int i, int j, string &s1, string &s2) {
        if(i >= s1.size() || j >= s2.size())
            return 0;

        // current character matches in both, so move both pointers and add 1 to answer
        if(s1[i] == s2[j]) {
            return 1 + solveRec(i + 1, j + 1, s1, s2);
        }

        // else, we either move i and keep j same, or vice-versa
        return max(solveRec(i + 1, j, s1, s2), solveRec(i, j + 1, s1, s2));
    }
};
```

---

## Example

Consider `s1 = "abcde"`, `s2 = "ace"` (`n=5, m=3`):

```text
i=4 ('e'): j=2('e') match → dp[4][2]=1+dp[5][3]=1
           j=1('c'),j=0('a'): no match → dp[4][1]=max(dp[5][1],dp[4][2])=1
                                dp[4][0]=max(dp[5][0],dp[4][1])=1

i=3 ('d'): no match with any of s2 → dp[3][j] = max(dp[4][j], dp[3][j+1])
           dp[3][2]=max(dp[4][2],0)=1, dp[3][1]=max(dp[4][1],dp[3][2])=1, dp[3][0]=max(dp[4][0],dp[3][1])=1

i=2 ('c'): j=1('c') match → dp[2][1]=1+dp[3][2]=1+1=2
           j=2('e'): no match → dp[2][2]=max(dp[3][2],dp[2][3])=max(1,0)=1
           j=0('a'): no match → dp[2][0]=max(dp[3][0],dp[2][1])=max(1,2)=2

i=1 ('b'): no match with any → dp[1][j]=max(dp[2][j],dp[1][j+1])
           dp[1][2]=max(dp[2][2],0)=1, dp[1][1]=max(dp[2][1],dp[1][2])=2, dp[1][0]=max(dp[2][0],dp[1][1])=2

i=0 ('a'): j=0('a') match → dp[0][0]=1+dp[1][1]=1+2=3
```

`dp[0][0] = 3` → LCS length is **3** (the subsequence "ace").

---

## Complexity

- **Time:** `O(n * m)` — one DP cell per `(i, j)` pair, computed in `O(1)`.
- **Space:** `O(n * m)` for `solveTab`'s full 2D table; `O(m)` for `solveSpaceOptimized`'s two rolling 1D arrays.

---

## Pattern to Remember

```text
dp[i][j] = LCS length of s1[i..] and s2[j..]
  match (s1[i]==s2[j])  → 1 + dp[i+1][j+1]
  no match               → max(dp[i+1][j], dp[i][j+1])

base: dp[n][*] = dp[*][m] = 0   (either string exhausted)
```

### Key Idea

> **Matching characters must be consumed together (diagonal move); mismatches force a branch — try skipping from either string and keep the longer result. Each row only needs the row below and itself, so two 1D arrays suffice instead of a full 2D table.**
