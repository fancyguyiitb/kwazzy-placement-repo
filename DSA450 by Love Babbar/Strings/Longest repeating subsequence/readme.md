# Longest Repeating Subsequence

## Problem

Given a string `s`, find the length of the **longest subsequence** that appears **at least twice** in `s`, such that the two occurrences don't reuse the exact same character position (each matched pair of characters must come from two different indices).

Examples:

```text
s = "aabb" → 2   ("aa" — one 'a' from index 0, the other from index 1; same for "bb")
s = "aab"  → 1   ("a" — the two 'a's at index 0 and 1)
```

---

## Intuition

This is exactly the **Longest Common Subsequence** of `s` with itself — with one crucial twist. Plain `LCS(s, s)` would trivially return the whole string (every character matches itself at the same index). To force a genuinely *repeated* subsequence, a match is only allowed to count when it comes from **two different indices** (`i != j`) — that single extra condition is what turns "LCS of a string with itself" (a trivial, uninteresting `n`) into "longest repeating subsequence" (a real combinatorial question).

---

## Approach

**Recursive brute force — `lcsRec(i, j, s)`:** same shape as standard LCS, walking two pointers `i` and `j` both over `s`.

1. Base case: `i >= s.size() || j >= s.size()` → `0`.
2. If `s[i] == s[j]` **and** `i != j`: this character can be part of the repeating subsequence — `1 + lcsRec(i+1, j+1, s)`.
3. Otherwise: `max(lcsRec(i+1, j, s), lcsRec(i, j+1, s))` — skip a character from one side or the other.

**Memoization — `lcsMemo(i, j, s, dp)`:** same recursion, caching `dp[i][j]`.

**Tabulation — `lcsTab(s)`:**

1. `dp[i][j]` = LRS-style LCS length of `s[i..]` and `s[j..]`, with the `i != j` restriction on matches.
2. Fill bottom-up, `i` and `j` both from `n-1` down to `0`:
   - If `s[i] == s[j] && i != j`: `dp[i][j] = 1 + dp[i+1][j+1]`.
   - Else: `dp[i][j] = max(dp[i+1][j], dp[i][j+1])`.
3. Return `dp[0][0]`.

---

## Code

```cpp
class Solution {
  public:
    int longestRepSubseq(string &s) { 
        return lcsMemo(s);
    }

    // Same recurrence as plain LCS(s, s), with one extra condition: a match only counts if it comes
    // from two DIFFERENT indices (i != j). Without that check, every character would trivially
    // "match itself" at i==j, making the whole string its own LCS — the i!=j guard is what forces
    // the matched subsequence to be a genuinely repeated occurrence, not just the string against itself.
    int lcsTab(string &s) {
        int n = s.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for(int i = n - 1; i >= 0; i--) {
            for(int j = n - 1; j >= 0; j--) {
                if(s[i] == s[j] && i != j)
                    dp[i][j] = 1 + dp[i + 1][j + 1];
                else
                    dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]);
            }
        }
        return dp[0][0];
    }

    int lcsMemo(string &s) {
        int n = s.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return lcsMemo(0, 0, s, dp);
    }

    int lcsMemo(int i, int j, string &s, vector<vector<int>> &dp) {
        if(i >= s.size() || j >= s.size()) 
            return 0;

        if(dp[i][j] != -1) 
            return dp[i][j];

        //if current chracters match, and they are not the same index, then we can include this character in our subsequence
        if(s[i] == s[j] && i != j)
            return dp[i][j] = 1 + lcsMemo(i + 1, j + 1, s, dp);

        return dp[i][j] = max(
            lcsMemo(i + 1, j, s, dp),
            lcsMemo(i, j + 1, s, dp)
        );
    }

    int lcsRec(int i, int j, string &s) {
        if(i >= s.size() || j >= s.size()) 
            return 0;

        //if current chracters match, and they are not the same index, then we can include this character in our subsequence
        if(s[i] == s[j] && i != j)
            return 1 + lcsRec(i + 1, j + 1, s);

        return max(
            lcsRec(i + 1, j, s),
            lcsRec(i, j + 1, s)
        );
    }
};
```

---

## Example

Consider `s = "aabb"` (`n=4`, expected answer `2`, e.g. `"aa"` or `"bb"`), traced via `lcsTab`:

```text
Base row/col (dp[4][*] and dp[*][4]) = 0

i=3('b'): j=3: i==j -> dp[3][3]=max(dp[4][3]=0,dp[3][4]=0)=0
          j=2('b'): match, i!=j -> dp[3][2]=1+dp[4][3]=1
          j=1('a'): no match -> dp[3][1]=max(dp[4][1]=0,dp[3][2]=1)=1
          j=0('a'): no match -> dp[3][0]=max(dp[4][0]=0,dp[3][1]=1)=1

i=2('b'): j=3('b'): match,i!=j -> dp[2][3]=1+dp[3][4]=1
          j=2: i==j -> dp[2][2]=max(dp[3][2]=1,dp[2][3]=1)=1
          j=1('a'): no match -> dp[2][1]=max(dp[3][1]=1,dp[2][2]=1)=1
          j=0('a'): no match -> dp[2][0]=max(dp[3][0]=1,dp[2][1]=1)=1

i=1('a'): j=3('b'): no match -> dp[1][3]=max(dp[2][3]=1,dp[1][4]=0)=1
          j=2('b'): no match -> dp[1][2]=max(dp[2][2]=1,dp[1][3]=1)=1
          j=1: i==j -> dp[1][1]=max(dp[2][1]=1,dp[1][2]=1)=1
          j=0('a'): match,i!=j -> dp[1][0]=1+dp[2][1]=1+1=2

i=0('a'): j=3('b'): no match -> dp[0][3]=max(dp[1][3]=1,dp[0][4]=0)=1
          j=2('b'): no match -> dp[0][2]=max(dp[1][2]=1,dp[0][3]=1)=1
          j=1('a'): match,i!=j -> dp[0][1]=1+dp[1][2]=1+1=2
          j=0: i==j -> dp[0][0]=max(dp[1][0]=2,dp[0][1]=2)=2
```

`dp[0][0] = 2` → longest repeating subsequence length is **2** (e.g. `"aa"`, from index `0` and `1`, or `"bb"`, from index `2` and `3`).

---

## Complexity

- **Time:** `O(n^2)` — every state `(i,j)` computed once, `O(1)` work per cell.
- **Space:** `O(n^2)` for `lcsTab`'s and `lcsMemo`'s tables.

---

## Pattern to Remember

```text
dp[i][j] = LRS length of s[i..] matched against s[j..]
  s[i] == s[j] AND i != j -> 1 + dp[i+1][j+1]
  otherwise                -> max(dp[i+1][j], dp[i][j+1])
```

### Key Idea

> **"Longest repeating subsequence" is LCS-of-a-string-with-itself plus a single guard clause (`i != j`) — that guard is the entire difference between a trivial answer (the whole string, matching itself position-for-position) and the actual interesting question (what subsequence genuinely repeats using two distinct sets of positions).**
