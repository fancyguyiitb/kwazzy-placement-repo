# Longest Palindromic Substring

Given a string `s`, return its longest **contiguous** substring that is a palindrome. If several have the maximum length, return the one that **starts first**.

This version uses **expand around center**, which is O(n²) time and O(1) space. The interval-recursion version is in [DP/Longest palindromic substring](../../DP/Longest%20palindromic%20substring/README.md).

## Class: `Solution`

| Member | Description |
|---|---|
| `string longestPalindrome(string &s)` | Tries every center, keeps the longest palindrome found, and returns `s.substr(bestStart, bestLen)`. |
| `int expand(string &s, int left, int right)` | Grows outward from `(left, right)` while both ends match and returns the palindrome's length. |

## Approach

Every palindrome mirrors around a **center**:
- odd length (`"aba"`): the center is a character → `expand(s, i, i)`
- even length (`"abba"`): the center is the gap between two characters → `expand(s, i, i + 1)`

A string of length `n` has `n` character centers and `n − 1` gap centers, so `2n − 1` in total. Every palindrome has exactly one center, so trying all of them is guaranteed to find the longest palindrome.

### `expand`
```
while ends are in bounds and s[left] == s[right]:  left--, right++
```
When the loop stops, `left` and `right` are each **one step past** the palindrome, so the palindrome is `s[left+1 .. right-1]`:
```
length = (right - 1) - (left + 1) + 1 = right - left - 1
```
For an even center where `s[i] != s[i+1]`, the loop never runs: `right − left − 1 = (i+1) − i − 1 = 0`, so there is no even palindrome there.

### Getting the start index back
Only `i` (the center) and `len` are known, so the start has to be computed:

| Case | Palindrome | Start |
|---|---|---|
| odd, center `i` | `(len−1)/2` characters on each side of `i` | `i − (len−1)/2` |
| even, center `i`,`i+1` | `len/2` characters from `i` leftward (including `i`) | `i − len/2 + 1` |

For even `len`, `(len−1)/2` (integer division) equals `len/2 − 1`, so both cases simplify to the **same formula**: `bestStart = i − (len−1)/2`.

### Tie-break
`if(len > bestLen)` is **strict**. Centers are scanned left to right, so among equal-length palindromes the first one found (the one that starts earliest) stays the answer.

## Dry run

`s = "cbbd"`

| i | odd `expand(i,i)` | even `expand(i,i+1)` | len | best |
|---|---|---|---|---|
| 0 | `"c"` → 1 | `c≠b` → 0 | 1 | not > 1, stays `start=0, len=1` |
| 1 | `"b"` → 1 | `b=b`, then `c≠d` → `"bb"` = 2 | 2 | **start = 1 − (1/2) = 1, len = 2** |
| 2 | `"b"` → 1 | `b≠d` → 0 | 1 | unchanged |
| 3 | `"d"` → 1 | `right` out of bounds → 0 | 1 | unchanged |

`s.substr(1, 2)` = **`"bb"`**

`s = "babad"`: center `i = 1` expands `"a" → "bab"` (len 3, start `1 − 1 = 0`). Center `i = 2` also gives length 3 (`"aba"`), but `3 > 3` is false, so the function returns **`"bab"`**.

## Complexity
- **Time:** O(n²). There are `2n − 1` centers, and each expansion is at most O(n). The worst case is a string like `"aaaa…"`, where every center expands far.
- **Space:** O(1) extra.

## Comparison of approaches

| Approach | Time | Space | Idea |
|---|---|---|---|
| Brute force | O(n³) | O(1) | check all `n²` substrings, O(n) check each |
| Memoized interval recursion (earlier version of this file) | O(n³) | O(n²) | best of `s[i..j-1]` and `s[i+1..j]` |
| Tabulation `isPal[i][j]` | O(n²) | O(n²) | `isPal[i][j] = s[i]==s[j] && isPal[i+1][j-1]` |
| **Expand around center (this file)** | **O(n²)** | **O(1)** | try every center, grow outward |
| Manacher's algorithm | O(n) | O(n) | reuses mirror information to avoid expanding again |

## Notes
- `right < s.size()` compares an `int` with `size_t`, which gives a `-Wsign-compare` warning with `-Wall`. It's harmless here, since `right` is never negative when compared. To silence it, use `(int)s.size()`.
- The `n <= 1` early return isn't strictly needed (the loop handles `n = 1`, and `n = 0` returns `substr(0, 1)` = `""`), but it makes the edge cases obvious.

## Tests
Compiled with `-Wall` and checked:

| input | output |
|---|---|
| `"babad"` | `"bab"` (not `"aba"`, which starts later) |
| `"forgeeksskeegfor"` | `"geeksskeeg"` |
| `"cbbd"` | `"bb"` |
| `"abba"` | `"abba"` |
| `"xyzzyabcba"` | `"abcba"` (length 5 beats `"yzzy"`) |
| `"aaaa"` | `"aaaa"` |
| `"abacdfgdcaba"` | `"aba"` |
| `"abc"` | `"a"` |
| `"a"` | `"a"` |
| `""` | `""` |
