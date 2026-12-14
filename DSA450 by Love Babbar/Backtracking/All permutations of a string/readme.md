# All Distinct Permutations of a String

## Problem

Given a string (possibly with repeated characters), return all of its distinct permutations, sorted lexicographically.

Example:

```text
s = "ABC"
→ ["ABC", "ACB", "BAC", "BCA", "CAB", "CBA"]

s = "AAB"
→ ["AAB", "ABA", "BAA"]
```

Nearly identical to [Distinct permutations of a string](../../Strings/District%20permutations%20of%20a%20string/readme.md) in `Strings/` — same algorithm, same bug, same fix.

---

## Intuition

Backtracking by fixing one position at a time: at position `idx`, try every *distinct* remaining character as the next fixed character (swapping it into place), recurse on the rest, then swap back (backtrack) before trying the next candidate. A `seen` set per recursion level skips characters already tried at that position, preventing duplicate permutations when the input has repeated characters (e.g. `"AAB"` only produces 3 distinct permutations, not `3! = 6`).

---

## Approach

**`solve(idx, s, ans)`**:

1. Base case: `idx >= s.size()` — every position fixed — record the current `s` as one permutation.
2. For each `i` from `idx` to the end: if `s[i]` hasn't already been tried at this level (`seen`), mark it tried, swap it into position `idx`, recurse with `idx + 1`, then swap back.

**`findPermutation(s)`** kicks off `solve`, then sorts the result (see bug note below).

---

## Bug found and fixed

**Output wasn't lexicographically sorted.** Swap-based backtracking tries characters in whatever order they currently sit in the string — not necessarily sorted order — so the resulting permutations come out in an order that depends on the swap mechanics, not alphabetical order. **Confirmed via a compiled test:** for `"ABC"`, the raw output was `ABC, ACB, BAC, BCA, CBA, CAB` — note `"CBA"` appearing *before* `"CAB"`, which `is_sorted()` correctly flagged as `false`.

**Fix:** added `sort(ans.begin(), ans.end());` before returning — this is the exact same fix already applied to the sibling "Distinct permutations of a string" file in `Strings/`, which has the identical underlying algorithm (and had the identical bug).

**Re-verified:** `"ABC"` now produces the correctly sorted `["ABC","ACB","BAC","BCA","CAB","CBA"]`, and `"AAB"` still correctly produces exactly 3 distinct permutations (duplicate-avoidance unaffected by the sort).

---

## Code

```cpp
class Solution {
  public:
    vector<string> findPermutation(string &s) {
        vector<string> ans;
        solve(0, s, ans);

        // BUG FIX: swap-based backtracking does NOT generate permutations in lexicographic
        // order (e.g. for "ABC" it produces ABC, ACB, BAC, BCA, CBA, CAB — "CBA" before "CAB"),
        // since swapping characters into place doesn't preserve sorted order the way a
        // "try remaining characters in sorted order" approach would. Confirmed via a compiled
        // test (is_sorted() on the raw output returned false). This problem expects the result
        // sorted lexicographically, so sort explicitly at the end — same fix as the sibling
        // "Distinct permutations of a string" file in Strings/, which has the identical algorithm
        // and the identical bug.
        sort(ans.begin(), ans.end());
        return ans;
    }

    void solve(int idx, string &s, vector<string> &ans) {
        if(idx >= s.size()) {
            ans.push_back(s);
            return;
        }

        unordered_set<char> seen; // to avoid duplicates at this level of recursion
        for(int i = idx; i < s.size(); i++) {
            if(seen.find(s[i]) != seen.end())
                continue; // skip duplicate characters

            seen.insert(s[i]);
            //swap the current index with the loop index to fix one character and permute the rest
            swap(s[idx], s[i]);
            //recurively call for the next index
            solve(idx + 1, s, ans);
            swap(s[idx], s[i]); // backtrack
        }
    }
};
```

---

## Example

Consider `s = "AAB"`:

```text
solve(0, "AAB"): seen={}
  i=0: s[0]='A' not seen -> seen={A}; swap(0,0) no-op
    solve(1, "AAB"): seen={}
      i=1: s[1]='A' not seen -> seen={A}; swap(1,1) no-op
        solve(2, "AAB"): idx>=size -> ans += "AAB"
      i=2: s[2]='B' not seen -> seen={A,B}; swap(1,2) -> "ABA"
        solve(2, "ABA"): idx>=size -> ans += "ABA"
        swap back -> "AAB"
  i=1: s[1]='A' ALREADY in seen (from i=0's s[0]='A') -> skip (prevents a duplicate "AAB")
  i=2: s[2]='B' not seen -> seen={A,B}; swap(0,2) -> "BAA"
    solve(1, "BAA"): ... eventually ans += "BAA"
    swap back -> "AAB"

raw ans (before sort): ["AAB", "ABA", "BAA"]  (already sorted in this particular case)
after sort: ["AAB", "ABA", "BAA"]  (unchanged here, but the sort matters for other inputs like "ABC")
```

`findPermutation("AAB")` returns **`["AAB", "ABA", "BAA"]`**.

---

## Complexity

- **Time:** `O(n! * n)` — up to `n!` permutations, each costing `O(n)` to build/copy, plus `O(n! log(n!))` for the final sort.
- **Space:** `O(n)` recursion stack, plus `O(n! * n)` for the output.

---

## Pattern to Remember

```text
solve(idx, s):
  if idx >= n: ans.push(s); return
  seen = {}
  for i from idx to n-1:
    if s[i] in seen: continue
    seen.add(s[i])
    swap(s[idx], s[i])
    solve(idx+1, s)
    swap(s[idx], s[i])   (backtrack)
sort(ans)   (swap order != sorted order — always sort explicitly if order matters)
```

### Key Idea

> **Swap-based permutation generation explores every distinct arrangement, but NOT in sorted order — whenever a problem explicitly wants lexicographic order, add an explicit sort rather than assuming the generation order happens to match it.**
