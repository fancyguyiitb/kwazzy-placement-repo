# Longest Palindromic Substring

## Problem
Given a string `s`, find the longest contiguous substring of `s` that is itself a palindrome.

## Approach — interval splitting
State: `solve(i, j)` = length of the longest palindromic substring within the range `s[i..j]` (inclusive), with the actual starting index of that palindrome written out through the by-reference `start` parameter.

Base case: `i < 0` or `j >= s.size()` (an empty/invalid range) → `0`.

Key insight: if `s[i..j]` is *itself* a palindrome, that's automatically the best possible answer for this range — nothing longer than the whole range can fit inside it, so return immediately (`start = i`, length `j - i + 1`). Otherwise, the longest palindrome within `s[i..j]` **cannot span the entire range** (since the range itself isn't a palindrome). A substring that doesn't include position `j` is entirely contained in `s[i..j-1]`; a substring that doesn't include position `i` is entirely contained in `s[i+1..j]`. Since a palindromic substring that *did* include both endpoints `i` and `j` would necessarily be the whole contiguous range `s[i..j]` (a substring is contiguous — including both ends means including everything between them) — which was already ruled out — the answer must lie strictly within one of those two smaller ranges. So:

```
solve(i, j) = j - i + 1                              if s[i..j] is a palindrome
            = max(solve(i, j-1), solve(i+1, j))       otherwise
```

`isPalindrome(s, e, st)` checks whether `st[s..e]` reads the same forwards and backwards, by walking inward from both ends until the pointers cross.

## How it works (as intended)

1. `getLongestPal(s)` calls `solve(0, n-1, start, s)` to search the whole string, then returns `s.substr(start, maxLen)`.
2. `solve(i, j, start, s)`:
   - If `s[i..j]` is a palindrome, record `start = i` and return its length `j - i + 1` directly.
   - Otherwise, recurse into both `s[i..j-1]` (dropping the right end) and `s[i+1..j]` (dropping the left end), each with their own local `start` tracker (`leftStart`, `rightStart`), and return whichever side found the longer palindrome — preferring the left side on a tie, so `start` is set from whichever branch's own tracker actually produced the winning length.

## Dry run (of the intended algorithm)

`s = "babad"` (indices `0..4`: `b,a,b,a,d`; a canonical example — `"bab"` and `"aba"` are both valid length-3 answers)

Recursion tree (only the palindrome checks and winning branches shown):

```
solve(0,4) "babad" — not a palindrome (b≠d)
├─ solve(0,3) "bada" — not a palindrome (b≠a)
│  ├─ solve(0,2) "bab" — IS a palindrome → len 3, start 0
│  └─ solve(1,3) "ada" — IS a palindrome → len 3, start 1
│  → tie (3 == 3), prefer left → len 3, start 0 ("bab")
└─ solve(1,4) "abad" — not a palindrome (a≠d)
   ├─ solve(1,3) "ada" — IS a palindrome → len 3, start 1
   └─ solve(2,4) "bad" — not a palindrome (b≠d)
      ├─ solve(2,3) "ba" — not a palindrome → both single chars, len 1 each, tie → "b" (start 2)
      └─ solve(3,4) "ad" — not a palindrome → both single chars, len 1 each, tie → "a" (start 3)
      → tie (1 == 1), prefer left → len 1, start 2 ("b")
   → left (3) beats right (1) → len 3, start 1 ("ada")
→ tie (3 == 3), prefer left → len 3, start 0 ("bab")
```

`getLongestPal` returns `s.substr(0, 3) = "bab"`.

## Complexity (as intended, if the bugs below were fixed)
- Time: exponential — every call that isn't an immediate palindrome branches into two smaller calls with no memoization anywhere in this file (unlike the [Longest Common Substring](../Longest%20Common%20Substring/README.md) or [Longest Palindromic Subsequence](../Longest%20palindromic%20subsequence/README.md) solutions in this repo, there's no `solveMem`/`solveTab` variant offered here at all), plus each call does an O(range length) `isPalindrome` check on top
- Space: O(n) recursion stack depth

## Note
This file does not compile, and even setting that aside, the `start`-tracking logic is broken:
- [longest_palindromic_substring.cpp:29](longest_palindromic_substring.cpp#L29) — `stat = leftStart;` references an undeclared variable `stat` (typo for `start`); this alone is a compile error.
- [longest_palindromic_substring.cpp:26](longest_palindromic_substring.cpp#L26) — `int rightLen = solve(i + 1, j, leftStart, s);` passes `leftStart` as the by-reference `start` output for the **right** branch's call, instead of `rightStart` (declared on line 24 but never actually used). Since both the left and right recursive calls end up writing into the *same* `leftStart` variable, whichever call happens to hit its "found a palindrome" base case last overwrites the other's result — corrupting the very value the tie-break logic depends on.
- [longest_palindromic_substring.cpp:32](longest_palindromic_substring.cpp#L32) — `start = rightLen;` assigns the palindrome **length** into `start` (which is meant to hold a starting *index*) when the right branch wins; it should assign `rightStart` instead.

Fixing this requires: renaming `stat` to `start`, passing `rightStart` (not `leftStart`) into the right-hand `solve()` call on line 26, and assigning `start = rightStart` (not `rightLen`) on line 32.
