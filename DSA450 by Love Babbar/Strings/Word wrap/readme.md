# Word Wrap Problem

## Problem

Given an array `arr` of word lengths (in order) and a maximum line width `k`, arrange the words into lines — each word on exactly one line, consecutive words on the same line separated by a single space, words never reordered — to **minimize the total cost**. The cost of a line (except the **last** line) is the square of the number of unused/extra spaces on it; the last line is never penalized, no matter how much space is left over.

Examples:

```text
arr = [3, 2, 2, 5], k = 6 → 10
```

---

## Intuition

At each word, there are exactly two choices: **extend the current line** by adding this word (if it still fits within `k`), or **close off the current line** (paying its leftover-space penalty) and **start a new line** with this word. This is a natural recursive decision, and the same subproblem — "best cost to place all remaining words, given the current line already has `spacesUsed` characters committed" — recurs, making it a clean DP.

The key trick that makes the "last line is free" rule work automatically: the recursion's base case (`idx >= arr.size()`, no words left) simply returns `0` — whatever partial line was being built when the words ran out never gets its penalty charged, since the penalty is only ever applied when explicitly **closing** a line to start the *next* one.

---

## Approach

**State: `(idx, spacesUsed)`** — `idx` is the next word still to be placed; `spacesUsed` is how many characters (words + the single spaces between them) are already committed on the **current** line being built (`0` means the current line hasn't started yet, i.e. word `idx` will be its first word).

**Recursive brute force — `solveRec(idx, spacesUsed, arr, k)`:**

1. Base case: `idx >= arr.size()` → `0` (no words left; the line in progress, whatever its leftover space, is never penalized — this is the "last line" rule).
2. Compute `newSpaces`: if `spacesUsed == 0` (line not yet started), it's just `arr[idx]` (no leading space needed); otherwise `spacesUsed + 1 + arr[idx]` (a space, then the word).
3. **Option A — same line**: if `newSpaces <= k`, the word fits: `sameLine = solveRec(idx+1, newSpaces, arr, k)`.
4. **Option B — new line**: only valid if the current line isn't empty (`spacesUsed > 0`, since an empty line can't be "closed"). Pay the penalty for the current line's leftover space, `remaining = k - spacesUsed`, then start a fresh line with word `idx` as its first word: `nextLine = remaining*remaining + solveRec(idx+1, arr[idx], arr, k)`.
5. Return `min(sameLine, nextLine)`.

**Memoization — `solveMem(idx, spacesUsed, arr, k, dp)`:** same recursion, caching `dp[idx][spacesUsed]`.

**Tabulation — `solveTab(arr, k)`:** same recurrence filled bottom-up, `idx` from `n-1` down to `0`, `spacesUsed` from `0` to `k`. `dp[n][*]` (the base row) stays at its default `0`, matching the base case. Returns `dp[0][0]`.

Note: this assumes every word's length is `<= k` (a word longer than the line width could never legally start any line) — a standard assumption for this classic problem, not specially guarded against here.

---

## Code

```cpp
class Solution {
  public:
    int solveWordWrap(vector<int> arr, int k) {
        return solveTab(arr, k);
    }

    // dp[idx][spacesUsed] mirrors solveRec(idx, spacesUsed); dp[n][*] stays 0 (the base row),
    // matching the "no words left, no cost" base case. Assumes every word length is <= k (a word
    // longer than the line width can never legally start its own line, and this implementation
    // doesn't special-case that — a standard assumption for this classic problem).
    int solveTab(vector<int> arr, int k) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int spacesUsed = 0; spacesUsed <= k; spacesUsed++) {
                
                int sameLine = INT_MAX, nextLine = INT_MAX;

                int newSpace;
                if(spacesUsed == 0)
                    newSpace = arr[idx];
                else    
                    newSpace = spacesUsed + 1 + arr[idx];

                if(newSpace <= k)
                    sameLine = dp[idx + 1][newSpace];

                if(spacesUsed > 0) {
                    int remaining = k - spacesUsed;
                    nextLine = remaining * remaining  + dp[idx + 1][arr[idx]];
                }

                dp[idx][spacesUsed] = min(sameLine, nextLine);
            }
        }

        return dp[0][0];
    }

    int solveMem(int idx, int spacesUsed, vector<int> &arr, int k, vector<vector<int>> &dp) {
        //base case: all places, return 0
        if(idx >= arr.size())
            return 0;
        
        if(dp[idx][spacesUsed] != -1)
            return dp[idx][spacesUsed];

        int sameLine = INT_MAX, nextLine = INT_MAX;

        int newSpace;
        if(spacesUsed == 0)
            newSpace = arr[idx];
        else    
            newSpace = spacesUsed + 1 + arr[idx];

        if(newSpace <= k)
            sameLine = solveMem(idx + 1, newSpace, arr, k, dp);

        if(spacesUsed > 0) {
            int remaining = k - spacesUsed;
            nextLine = remaining * remaining  + solveMem(idx + 1, arr[idx], arr, k, dp);
        }

        return dp[idx][spacesUsed] = min(sameLine, nextLine);
    }

    // state: (idx, spacesUsed) — idx is the next word still to be placed, spacesUsed is how many
    // characters (words + single spaces between them) are already committed on the CURRENT line
    // being built (0 means the current line is still empty / about to start with word idx).
    // At each word, there are two choices: (a) append it to the current line if it still fits, or
    // (b) close off the current line (paying a penalty for its leftover space) and start a new
    // line with this word. The last line is never penalized, since idx reaching arr.size() (no
    // words left) returns 0 immediately, regardless of how much of that final line is unused.
    int solveRec(int idx, int spacesUsed, vector<int> &arr, int k) {
        //base case
        if(idx >= arr.size())
            return 0;

        int sameLine = INT_MAX, nextLine = INT_MAX;

        //add current word to existing line
        int newSpaces;

        //if this is first word, we dont add 1 yet
        if(spacesUsed == 0)
            newSpaces = arr[idx];
        else    
            newSpaces = spacesUsed + 1 + arr[idx];

        //if the current word fits in current line,
        if(newSpaces <= k)
            sameLine = solveRec(idx + 1, newSpaces, arr, k);

        // Break the current line and start a new line
        // Only possible if the current line isn't empty
        if(spacesUsed > 0) {
            int remaining = k - spacesUsed;
            nextLine = remaining * remaining + solveRec(idx + 1, arr[idx], arr, k);
        }

        //return minimum cost
        return min(sameLine, nextLine);
    }
};
```

---

## Example

Consider `arr = [3, 2, 2, 5]`, `k = 6`, traced via `solveTab` (base row `dp[4][*] = 0`):

```text
idx=3 (word=5):
  spacesUsed=0: newSpace=5<=6 -> sameLine=dp[4][5]=0                        dp[3][0]=0
  spacesUsed=1: newSpace=1+1+5=7>6 -> INF; remaining=5,nextLine=25+0=25     dp[3][1]=25
  spacesUsed=2: newSpace=8>6 -> INF; remaining=4,nextLine=16                dp[3][2]=16
  spacesUsed=3: newSpace=9>6 -> INF; remaining=3,nextLine=9                 dp[3][3]=9
  spacesUsed=4: newSpace=10>6 -> INF; remaining=2,nextLine=4                dp[3][4]=4
  spacesUsed=5: newSpace=11>6 -> INF; remaining=1,nextLine=1                dp[3][5]=1
  spacesUsed=6: newSpace=12>6 -> INF; remaining=0,nextLine=0                dp[3][6]=0

idx=2 (word=2):
  spacesUsed=0: newSpace=2<=6 -> sameLine=dp[3][2]=16                       dp[2][0]=16
  spacesUsed=1: newSpace=4<=6 -> sameLine=dp[3][4]=4; nextLine=25+dp[3][2]=41   dp[2][1]=4
  spacesUsed=2: newSpace=5<=6 -> sameLine=dp[3][5]=1; nextLine=16+16=32     dp[2][2]=1
  spacesUsed=3: newSpace=6<=6 -> sameLine=dp[3][6]=0; nextLine=9+16=25      dp[2][3]=0
  ...(spacesUsed 4,5,6 not needed for this trace)

idx=1 (word=2):
  spacesUsed=0: newSpace=2<=6 -> sameLine=dp[2][2]=1                        dp[1][0]=1
  spacesUsed=3: newSpace=6<=6 -> sameLine=dp[2][6]=16; nextLine=9+dp[2][2]=9+1=10   dp[1][3]=10

idx=0 (word=3):
  spacesUsed=0: newSpace=3<=6 -> sameLine=dp[1][3]=10                       dp[0][0]=10
```

`solveWordWrap` returns **10** — achieved by: line 1 = `[3]` alone (cost `(6-3)^2=9`), line 2 = `[2,2]` (`2+1+2=5`, cost `(6-5)^2=1`), line 3 (last) = `[5]` alone (no cost). Total: `9+1+0=10`.

---

## Complexity

- **Time:** `O(n*k)` for the memoized/tabulated versions — every state `(idx, spacesUsed)` computed once, `O(1)` work per cell.
- **Space:** `O(n*k)` for `solveTab`'s/`solveMem`'s table.

---

## Pattern to Remember

```text
dp[idx][spacesUsed] = min cost to place words[idx..] given `spacesUsed` chars already on the
                       current line
  sameLine (only if it fits): dp[idx+1][spacesUsed + 1 + arr[idx]]   (or just arr[idx] if line empty)
  nextLine (only if current line non-empty): (k-spacesUsed)^2 + dp[idx+1][arr[idx]]
  dp[idx][spacesUsed] = min(sameLine, nextLine)

base case (idx == n): 0   <- this is what makes the LAST line free of penalty
```

### Key Idea

> **"The last line is never penalized" doesn't need a special final-line check — it falls out naturally from the recursion's structure, since the penalty is only ever charged when actively *closing* a line to start the next one, and there's no "next line" to start once the words run out.**
