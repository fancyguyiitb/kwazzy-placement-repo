# Distinct Permutations of a String

## Problem

Given a string `s` (possibly with repeated characters), find all of its **distinct permutations**, returned in **lexicographically sorted order**.

Examples:

```text
s = "ABC" → ["ABC", "ACB", "BAC", "BCA", "CAB", "CBA"]
s = "AAB" → ["AAB", "ABA", "BAA"]   (not 6 = 3! permutations, since 'A' repeats)
```

---

## Intuition

The standard **swap-based backtracking** for permutations picks, at each position `idx`, one of the remaining characters (`idx..end`) to place there, swaps it into position, recurses on the rest, then swaps back (backtrack) to try the next choice. To avoid generating the same permutation multiple times when a character repeats, a `set<char>` tracks which character *values* have already been tried at the current position — if `s[i]` is a repeat of something already tried at this `idx`, it's skipped.

This correctly produces every **distinct** permutation exactly once — but swapping characters into place doesn't naturally produce them in lexicographic order (unlike a "fix positions, iterate candidates in sorted order" approach would). So the results need an explicit final sort.

---

## Approach

**`findPermutation(s)`:**

1. Call `solve(s, 0, ans)` to generate every distinct permutation via backtracking.
2. **Sort `ans`** before returning — the swap-based generation order isn't lexicographic (verified: for `"ABC"` it produces `ABC, ACB, BAC, BCA, CBA, CAB`, with `"CBA"` appearing before `"CAB"`), so this explicit sort is what makes the final output match the expected lexicographically sorted order.

**`solve(s, idx, ans)`:**

1. Base case: `idx >= s.size()` — every position has been fixed, so `s` (in its current, fully-permuted state) is one complete permutation. Push a copy of it to `ans`.
2. For each `i` from `idx` to the end:
   - Skip `s[i]` if its *value* has already been tried at this `idx` (tracked via `st`) — this is what prevents duplicate permutations from repeated characters.
   - Swap `s[i]` into position `idx`, recurse to `idx+1`, then swap back (backtrack) so the next iteration sees `s` in its original order for this level.

---

## Code

```cpp
class Solution {
  public:
    vector<string> findPermutation(string &s) {
        vector<string> ans;
        solve(s, 0, ans);

        // The swap-based backtracking below does NOT generate permutations in lexicographic order
        // (e.g. for "ABC" it produces ABC, ACB, BAC, BCA, CBA, CAB — "CBA" before "CAB"), since
        // swapping characters into place doesn't preserve sorted order the way a fixed-position,
        // "iterate remaining characters in sorted order" approach would. This problem expects the
        // result sorted lexicographically, so sort explicitly at the end.
        sort(ans.begin(), ans.end());
        return ans;
    }

    // At each call, positions [0, idx) are already fixed (finalized for this branch), and we try
    // every distinct character from [idx, end) as the next fixed character at position idx.
    void solve(string &s, int idx, vector<string> &ans) {
        if(idx >= s.size()) {
            ans.push_back(s);
            return;
        }

        // tracks which character values have already been tried at this idx, so that duplicate
        // letters in s (e.g. "AAB") don't generate the same permutation more than once
        set<char> st;

        for(int i = idx; i < s.size(); i++) {
            if(st.find(s[i]) != st.end()) 
                continue; //avoiding duplicates
            st.insert(s[i]);

            swap(s[i], s[idx]); //bring s[i] into position idx

            solve(s, idx + 1, ans);

            swap(s[i], s[idx]); //backtrack: restore s so sibling iterations see the original order
        }
    }
};
```

---

## Example

Consider `s = "AAB"`:

```text
solve(idx=0), st={}
  i=0: s[0]='A' not in st -> try. swap(s[0],s[0]) no-op, s="AAB"
    solve(idx=1), st={}
      i=1: s[1]='A' not in st -> try. swap(s[1],s[1]) no-op, s="AAB"
        solve(idx=2): push "AAB"
      i=2: s[2]='B' not in st -> try. swap(s[2],s[1]) -> s="ABA"
        solve(idx=2): push "ABA"
        swap back -> s="AAB"
    (backtrack idx=0) swap back, s="AAB"
  i=1: s[1]='A' already in st ('A' tried above) -> skip
  i=2: s[2]='B' not in st -> try. swap(s[2],s[0]) -> s="BAA"
    solve(idx=1), st={}
      i=1: 'A' not in st -> try, no-op swap, s="BAA"
        solve(idx=2): push "BAA"
      i=2: 'A' already in st -> skip
    swap back -> s="AAB"

raw ans = ["AAB", "ABA", "BAA"]  (already sorted here, but not guaranteed in general)
sort(ans) -> ["AAB", "ABA", "BAA"]
```

`findPermutation("AAB")` returns **`["AAB", "ABA", "BAA"]`** — 3 distinct permutations, not `3! = 6`, since `'A'` repeats.

---

## Complexity

- **Time:** `O(n! * n)` — up to `n!` distinct permutations (fewer with repeated characters), each taking `O(n)` to copy into `ans`; plus `O(n! log n!)` for the final sort.
- **Space:** `O(n! * n)` for the output, plus `O(n)` recursion depth.

---

## Pattern to Remember

```text
solve(idx):
  idx == n: record current s as one permutation
  for each DISTINCT character value in s[idx..n-1]:
    swap it into position idx
    recurse to idx+1
    swap back (backtrack)

sort the final list — swap-based generation order isn't lexicographic on its own
```

### Key Idea

> **A `set` at each recursion level is the standard way to dedupe permutations from repeated characters — but deduping and sorting are two separate concerns; a technique that correctly avoids duplicates doesn't automatically produce sorted output, so don't assume backtracking order matches the required output order without checking.**
