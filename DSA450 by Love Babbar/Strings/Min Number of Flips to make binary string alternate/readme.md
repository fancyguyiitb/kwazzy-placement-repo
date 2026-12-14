# Minimum Number of Flips to Make a Binary String Alternate

## Problem

Given a binary string `s`, find the **minimum number of characters to flip** (`0` ↔ `1`) so that no two adjacent characters are the same (i.e. `s` becomes alternating).

Examples:

```text
s = "0011" → 2   (flip to "0101" or "1010")
s = "0110" → 1   (flip to "0101" or "1010")
```

---

## Intuition

Any alternating binary string is **exactly one of two fixed patterns**: `"0101..."` or `"1010..."`. At every position `i`, a character either matches the `"0101..."` pattern's expected value, or it matches the `"1010..."` pattern's expected value — since those two patterns are bitwise complements of each other at every index, it's never both and never neither. This means: count the mismatches against just **one** of the two patterns (say `"0101..."`), and the mismatch count against the *other* pattern is automatically `n` minus that — no second pass needed.

---

## Approach

1. `flips1 = 0` — mismatches against the `"0101..."` pattern (even indices expect `'0'`, odd indices expect `'1'`).
2. Scan every index `i`: if `s[i]` doesn't match what `"0101..."` expects there, increment `flips1`.
3. The flips needed for the other pattern, `"1010..."`, is `n - flips1` (every position that matched `"0101..."` necessarily mismatches `"1010..."`, and vice versa).
4. Return `min(flips1, n - flips1)`.

---

## Code

```cpp
class Solution {
  public:
    // Any alternating binary string is exactly one of two fixed patterns: "0101..." or "1010...".
    // At every position, a character either matches the "0101..." pattern or matches the "1010..."
    // pattern — never both, never neither (they're bitwise complements of each other at every
    // index). So counting mismatches against ONE pattern is enough: mismatches against the other
    // pattern is automatically n minus that count, no second pass needed.
    int minFlips(string& s) {
        //we can either convert to 0101... or 1010... 
        int flips1 = 0; //flips to convert to 0101...
        int n = s.length();

        for(int i=0; i < n; i++) {
            if(i%2 == 0 && s[i] != '0') { //even index, should be 0
                flips1++;
            }
            else if(i%2 == 1 && s[i] != '1') { //odd index, should be 1
                flips1++;
            }
        }

        return min(flips1, n - flips1); //flips to convert to 1010... is n - flips1
    }
};
```

---

## Example

Consider `s = "0011"` (`n = 4`):

```text
i=0: expect '0' (even), s[0]='0' -> match
i=1: expect '1' (odd),  s[1]='0' -> mismatch -> flips1=1
i=2: expect '0' (even), s[2]='1' -> mismatch -> flips1=2
i=3: expect '1' (odd),  s[3]='1' -> match

flips1 = 2, n - flips1 = 4 - 2 = 2
min(2, 2) = 2
```

`minFlips` returns **2** — e.g. flipping indices `1` and `2` gives `"0101"`.

---

## Complexity

- **Time:** `O(n)` — single pass over `s`.
- **Space:** `O(1)`.

---

## Pattern to Remember

```text
flips1 = count of mismatches against "0101..." pattern (even idx -> '0', odd idx -> '1')
flips2 = n - flips1   (mismatches against the complementary "1010..." pattern)
answer = min(flips1, flips2)
```

### Key Idea

> **When there are exactly two mutually-exclusive-and-exhaustive target patterns, counting matches against one automatically gives you the count for the other — no need to scan twice when the two possibilities are perfect complements of each other.**
