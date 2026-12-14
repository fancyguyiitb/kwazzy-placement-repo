# Balanced Splits of a Binary String

## Problem

Given a binary string `s`, split it into the **maximum number of contiguous pieces**, each containing an **equal number of `0`s and `1`s**. Return that maximum count, or `-1` if `s` can't be fully partitioned this way (i.e. its total count of `0`s and `1`s isn't equal).

Examples:

```text
s = "0101" → 2   ("01" + "01")
s = "0011" → 1   (only the whole string is balanced; no earlier split point works)
s = "0001" → -1  (3 zeroes, 1 one — totals don't match, no full partition possible)
```

---

## Intuition

Track the **cumulative** counts of `0`s and `1`s as you scan `s` from the start — not reset after each split, but running from position `0` the whole way through. Whenever those cumulative counts become equal at some position, that's meaningful: everything since the **previous** such equal point must itself have contained an equal number of `0`s and `1`s (since the running difference returned to the same value it had before), meaning that in-between stretch is itself a valid balanced piece. So splitting **greedily** — cutting at every point the cumulative counts are equal — is guaranteed to produce the maximum possible number of balanced pieces.

---

## Approach

1. `count = 0`, `zeroes = 0`, `ones = 0`.
2. Scan each character of `s`, incrementing `zeroes` or `ones` accordingly.
3. **Whenever `zeroes == ones`** (cumulative, from the start), increment `count` — this marks a valid greedy split point.
4. After the scan, if the **final** `zeroes != ones`, the string's overall counts don't match, so it can never be fully partitioned into balanced pieces — return `-1`.
5. Otherwise, return `count` — the number of times the running balance returned to equal, which is exactly the maximum number of balanced pieces.

---

## Code

```cpp
class Solution {
public:
    // Counts are kept CUMULATIVE from the very start of s (not reset after each split) — that's
    // deliberate, not a bug: whenever the running totals are equal, everything since the LAST such
    // equal point must itself have contributed an equal number of 0s and 1s (since the running
    // difference returned to the same value), so that stretch is a valid balanced piece on its own.
    // Splitting greedily at every such point maximizes the total piece count.
    int maxSubStr(string &s) {
        int count = 0;
        int zeroes = 0, ones = 0;
        for (char c : s) {
            if (c == '0') {
                zeroes++;
            } else {
                ones++;
            }
            if (zeroes == ones) {
                count++; //at every point where zeroes and ones are equal, we can split the string into two parts
            }
        }

        if (zeroes != ones) {
            return -1; //if the number of zeroes and ones are not equal, we cannot split the string into two equal parts
        }

        return count;
    }};
```

---

## Example

Consider `s = "0110"`:

```text
c='0': zeroes=1, ones=0 -> not equal
c='1': zeroes=1, ones=1 -> equal! count=1
c='1': zeroes=1, ones=2 -> not equal
c='0': zeroes=2, ones=2 -> equal! count=2

final zeroes(2) == ones(2) -> return count = 2
```

`maxSubStr` returns **2** — split as `"01"` + `"10"`, both balanced.

Now consider `s = "0001"` (3 zeroes, 1 one overall):

```text
c='0': zeroes=1,ones=0 -> no
c='0': zeroes=2,ones=0 -> no
c='0': zeroes=3,ones=0 -> no
c='1': zeroes=3,ones=1 -> no

final zeroes(3) != ones(1) -> return -1
```

`maxSubStr` returns **-1** — the string can never be fully split into balanced pieces.

---

## Complexity

- **Time:** `O(n)` — single pass over `s`.
- **Space:** `O(1)` — a few running counters.

---

## Pattern to Remember

```text
zeroes = ones = count = 0
for c in s:
  increment zeroes or ones
  if zeroes == ones: count++          // greedy split point
return count if zeroes == ones (overall) else -1
```

### Key Idea

> **A running balance returning to a previously-seen value always marks a "self-contained" segment since that point — splitting greedily at every such return is optimal precisely because it can never prevent a later split point from also being found (the counts are cumulative, so future equal-points are unaffected by past ones).**
