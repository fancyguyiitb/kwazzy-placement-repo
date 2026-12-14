# Longest Common Subsequence of 3 Strings

## Problem

Given three strings `s1`, `s2`, `s3`, find the length of their **longest common subsequence** — a subsequence that appears (not necessarily contiguously, but in order) in all three strings.

Examples:

```text
s1 = "geeks", s2 = "geeksfor", s3 = "geeksforgeeks" → 5   ("geeks")
s1 = "abcd1e2",  s2 = "bc12ea",  s3 = "bd1ea"       → 3   ("b1e" or similar)
```

---

## Intuition

This is the standard LCS-of-2-strings idea extended to a third dimension: walk `s1`, `s2`, `s3` with indices `i`, `j`, `k`. If the current characters at all three positions match, that character is part of the LCS and we advance all three indices together. Otherwise, we must skip one character from one of the three strings and take the best of the three resulting subproblems — the state (`i`, `j`, `k`) fully describes "how much of each string is left to consider."

---

## Approach

**Recursive brute force — `solveRec(i, j, k, s1, s2, s3)`:**

1. Base case: if any index reaches the end of its string (`i >= s1.size() || j >= s2.size() || k >= s3.size()`), no more characters can be matched → `0`.
2. If `s1[i] == s2[j] && s2[j] == s3[k]`: this character is common to all three → `1 + solveRec(i+1, j+1, k+1, ...)`.
3. Otherwise, skip one character at a time from each string and take the best: `max(solveRec(i+1,j,k,...), solveRec(i,j+1,k,...), solveRec(i,j,k+1,...))`.

**Memoization — `solveMem(i, j, k, s1, s2, s3, dp)`:** same recursion, caching `dp[i][j][k]` in a 3D table (initialized to `-1`).

**Tabulation — `solveTab(s1, s2, s3)`:**

1. `dp[i][j][k]` = LCS length of `s1[i..]`, `s2[j..]`, `s3[k..]`.
2. Fill bottom-up, `i` from `a-1` down to `0`, `j` from `b-1` down to `0`, `k` from `c-1` down to `0` (`a`, `b`, `c` being the three string lengths):
   - If `s1[i] == s2[j] && s2[j] == s3[k]`: `dp[i][j][k] = 1 + dp[i+1][j+1][k+1]`.
   - Else: `dp[i][j][k] = max(dp[i+1][j][k], dp[i][j+1][k], dp[i][j][k+1])`.
3. Return `dp[0][0][0]`.

**Space-optimized tabulation — `solveSpaceOptimised(s1, s2, s3)`:**

Since layer `i` of the 3D table only ever reads layer `i+1`, the first dimension can be dropped: two 2D arrays (`next` = layer `i+1`, `curr` = layer being built) replace the full 3D table, with `next = curr` after each `i` pass. The answer ends up in `next[0][0]` once the outer loop finishes.

---

## Code

```cpp
class Solution {
  public:
    int lcsOf3(string& s1, string& s2, string& s3) {
        return solveSpaceOptimised(s1, s2, s3);
    }

    int solveSpaceOptimised(string &s1, string &s2, string &s3) {
        int a = s1.size(), b = s2.size(), c = s3.size();

        vector<vector<int>> next(b + 1, vector<int>(c + 1, 0));
        vector<vector<int>> curr(b + 1, vector<int>(c + 1, 0));

        for(int i = a - 1; i >= 0; i--) {
            for(int j = b - 1; j >= 0; j--) {
                for(int k = c - 1; k >= 0; k--) {
                    // if current characters match for all three strings
                    if(s1[i] == s2[j] && s2[j] == s3[k])
                        curr[j][k] = 1 + next[j + 1][k + 1];
                    else
                        curr[j][k] = max({
                            // skip s[i]
                            next[j][k],
                            // skip s[j]
                            curr[j + 1][k],
                            // skip s[k]
                            curr[j][k + 1]
                        });
                }
            }
            next = curr;
        }
        // next[0][0] will contain the answer for the whole strings
        return next[0][0];
    }

    int solveTab(string &s1, string &s2, string &s3) {
        int a = s1.size(), b = s2.size(), c = s3.size();
        vector<vector<vector<int>>> dp(a + 1, vector<vector<int>>(b + 1, vector<int>(c + 1, 0)));

        for(int i = a - 1; i >= 0; i--) {
            for(int j = b - 1; j >= 0; j--) {
                for(int k = c - 1; k >= 0; k--) {
                    // if current characters match for all three strings
                    if(s1[i] == s2[j] && s2[j] == s3[k])
                        dp[i][j][k] = 1 + dp[i + 1][j + 1][k + 1];
                    else
                        dp[i][j][k] = max({
                            // skip s[i]
                            dp[i + 1][j][k],
                            // skip s[j]
                            dp[i][j + 1][k],
                            // skip s[k]
                            dp[i][j][k + 1]
                        });
                }
            }
        }
        return dp[0][0][0];
    }

    int solveMem(int i, int j, int k, string &s1, string &s2, string &s3, vector<vector<vector<int>>> &dp) {
        if(i >= s1.size() || j >= s2.size() || k >= s3.size())
            return 0;

        if(dp[i][j][k] != -1)
            return dp[i][j][k];

        // if current characters match for all three strings
        if(s1[i] == s2[j] && s2[j] == s3[k])
            return dp[i][j][k] = 1 + solveRec(i + 1, j + 1, k + 1, s1, s2, s3);

        // if current characters do not match for all three strings
        return dp[i][j][k] = max({
            // skip s1[i]
            solveMem(i  + 1, j, k, s1, s2, s3, dp),
            // skip s2[j]
            solveMem(i, j + 1, k, s1, s2, s3, dp),
            // skip s3[k]
            solveMem(i, j, k + 1, s1, s2, s3, dp)
        });
    }

    int solveRec(int i, int j, int k, string &s1, string &s2, string &s3) {
        if(i >= s1.size() || j >= s2.size() || k >= s3.size())
            return 0;

        // if current characters match for all three strings
        if(s1[i] == s2[j] && s2[j] == s3[k])
            return 1 + solveRec(i + 1, j + 1, k + 1, s1, s2, s3);

        // if current characters do not match for all three strings
        return max({
            // skip s[i]
            solveRec(i + 1, j, k, s1, s2, s3),
            // skip s[j]
            solveRec(i, j + 1, k, s1, s2, s3),
            // skip s[k]
            solveRec(i, j, k + 1, s1, s2, s3)
        });
    }
};
```

---

## Example

Consider `s1 = "ab"`, `s2 = "ba"`, `s3 = "ab"` (`a=b=c=2`):

```text
i=1 (s1[1]='b'):
  j=1 (s2[1]='a'):
    k=1 (s3[1]='b'): 'a'=='b'? no → max(dp[2][1][1]=0, dp[1][2][1]=0, dp[1][1][2]=0) = 0
    k=0 (s3[0]='a'): 'a'=='a'? but s1[1]='b'≠'a' → no match →
      max(dp[2][1][0]=0, dp[1][2][0]=0, dp[1][1][1]=0) = 0
  j=0 (s2[0]='b'):
    k=1 (s3[1]='b'): 'b'=='b' && 'b'=='b' → match → dp[1][0][1] = 1 + dp[2][1][2] = 1
    k=0 (s3[0]='a'): 'b'=='a'? no → max(dp[2][0][0]=0, dp[1][1][0]=0, dp[1][0][1]=1) = 1

i=0 (s1[0]='a'):
  j=1 (s2[1]='a'):
    k=1 (s3[1]='b'): 'a'=='a' but ≠'b' → no match → max(dp[1][1][1]=0, dp[0][2][1]=0, dp[0][1][2]=0) = 0
    k=0 (s3[0]='a'): 'a'=='a'&&'a'=='a' → match → dp[0][1][0] = 1 + dp[1][2][1] = 1
  j=0 (s2[0]='b'):
    k=1 (s3[1]='b'): 'a'=='b'? no → max(dp[1][0][1]=1, dp[0][1][1]=0, dp[0][0][2]=0) = 1
    k=0 (s3[0]='a'): 'a'=='b'? no → max(dp[1][0][0]=1, dp[0][1][0]=1, dp[0][0][1]=1) = 1
```

`dp[0][0][0] = 1` → LCS length is **1** (e.g. `"a"` or `"b"`).

---

## Complexity

- **Time:** `O(a·b·c)` — every state `(i, j, k)` computed once, `O(1)` work per cell.
- **Space:** `O(a·b·c)` for `solveTab`'s full 3D table; `O(b·c)` for `solveSpaceOptimised`'s two rolling 2D layers.

---

## Pattern to Remember

```text
dp[i][j][k] = LCS length of s1[i..], s2[j..], s3[k..]
  match (s1[i]==s2[j]==s3[k]) → 1 + dp[i+1][j+1][k+1]
  no match                    → max(dp[i+1][j][k], dp[i][j+1][k], dp[i][j][k+1])
```

### Key Idea

> **Extending LCS to N strings just adds one more dimension to the state — match advances every index together, mismatch tries skipping one string at a time and takes the max.**
