# Smallest Window Containing All Characters of Another String

## Problem

Given strings `s` and `p`, find the **smallest contiguous substring** of `s` that contains every character of `p` (including duplicates — if `p` has two `a`s, the window needs at least two `a`s too). Return `""` if no such window exists.

Examples:

```text
s = "ADOBECODEBANC", p = "ABC" → "BANC"
s = "a", p = "aa" → ""   (s doesn't have enough 'a's)
```

---

## Intuition

This is the classic **sliding window** ("minimum window substring") technique: grow the window from the right until it contains everything `p` needs, then greedily shrink it from the left as long as it's still valid, recording the smallest valid window seen. The key bookkeeping challenge is efficiently tracking "does the current window satisfy every character requirement" without rescanning the whole window on every step.

This implementation tracks that with a **count-based** trick: `required` is the *total* number of characters needed (summed across all types — e.g. `p = "aa"` gives `required = 2`), and `formed` is a running count where each new occurrence of a character only contributes to `formed` if it's still *needed* (`have[idx] <= need[idx]`). This caps each character type's contribution to `formed` at exactly its own requirement, so `formed` can only reach `required` once **every** character type's need is fully satisfied — no type can "fake" satisfying the window by overshooting.

---

## Approach

1. Guard: if `p` is longer than `s`, no window can possibly contain it — return `""`.
2. Build `need[]`: frequency of each character required from `p`.
3. Two pointers `left`, `right` sweep `s`. For each `right`:
   - Add `s[right]` to `have[]`. If this occurrence is still within what's needed (`have[idx] <= need[idx]`), increment `formed`.
   - **While `formed == required`** (the window is currently valid): record it if it's the smallest seen so far, then try shrinking from the left — remove `s[left]` from `have[]` (decrementing `formed` first if this removal would drop below what's needed), and advance `left`.
4. Return the substring at the best recorded `(bestStart, bestLen)`, or `""` if none was ever found.

---

## Bug found and fixed

The character-frequency tables were sized `26` and indexed via `c - 'a'`, assuming **lowercase-only** input. Testing against the classic example for this exact problem — `s = "ADOBECODEBANC"`, `p = "ABC"` (mixed/uppercase, as is standard for this problem) — **crashed** with an out-of-bounds vector assertion: `'A' - 'a' = -32`, which as an unsigned vector index becomes an enormous out-of-bounds value. Fixed by sizing the tables to `256` and indexing directly by the raw `unsigned char` value (no `- 'a'` offset), which safely handles any character. Verified against multiple cases including the uppercase example, which now correctly returns `"BANC"`.

---

## Code

```cpp
class Solution {
public:
    // `required` = TOTAL count of characters needed (sum over all types, e.g. p="aa" -> required=2),
    // and `formed` is a per-type-capped running count: each occurrence only increments `formed` if
    // it's still needed (have[idx] <= need[idx]), so a character's contribution to `formed` can
    // never exceed its own requirement. formed reaches `required` exactly when every character
    // type's need is fully met — a valid alternative to the more common "count of satisfied
    // DISTINCT character types" formulation of this sliding window.
    string minWindow(string &s, string &p) {

        if(p.size() > s.size())
            return "";

        // Sized 256 and indexed by the raw (unsigned) character value, not `c - 'a'` — a 26-slot,
        // 'a'-relative table only works for lowercase input. Indexing with `c - 'a'` on an
        // uppercase letter (or any character before 'a') produces a negative index, which as an
        // unsigned vector index becomes a huge out-of-bounds value — confirmed via testing: the
        // classic example s="ADOBECODEBANC", p="ABC" crashes with an out-of-bounds assertion on
        // the 26-slot version, since 'A' - 'a' = -32.
        vector<int> need(256, 0);
        vector<int> have(256, 0);

        // Frequency required from p
        for(unsigned char c : p)
            need[c]++;

        int required = p.size();
        int formed = 0;

        int left = 0;

        int bestStart = -1;
        int bestLen = INT_MAX;

        for(int right = 0; right < s.size(); right++) {

            unsigned char idx = s[right];
            have[idx]++;

            // This occurrence actually satisfies a required character
            if(have[idx] <= need[idx])
                formed++;

            // Window contains everything required
            while(formed == required) {

                // Update answer
                int windowLen = right - left + 1;

                if(windowLen < bestLen) {
                    bestLen = windowLen;
                    bestStart = left;
                }

                // Remove left character
                unsigned char leftIdx = s[left];

                if(have[leftIdx] <= need[leftIdx])
                    formed--;

                have[leftIdx]--;
                left++;
            }
        }

        if(bestStart == -1)
            return "";

        return s.substr(bestStart, bestLen);
    }
};
```

---

## Example

Consider `s = "ADOBECODEBANC"`, `p = "ABC"` (`need = {A:1, B:1, C:1}`, `required = 3`):

```text
right sweeps through s, expanding the window and growing `formed` as A, B, C are first encountered.
Once formed==3 (window = "ADOBEC", right at index 5), shrink from the left:
  left=0('A'): removing it would drop have['A'] below need['A'] -> formed-- (window no longer valid)
  record "ADOBEC" (length 6) as best so far, then left advances past 'A'

... the window keeps expanding right and shrinking left, and the algorithm eventually finds
the smallest valid window is "BANC" (length 4), ending when right reaches the final 'C'.
```

`minWindow("ADOBECODEBANC", "ABC")` returns **"BANC"**.

---

## Complexity

- **Time:** `O(|s| + |p|)` — `right` and `left` each traverse `s` at most once combined (standard sliding window amortized analysis).
- **Space:** `O(1)` — the `need`/`have` tables are fixed-size (256 slots), independent of input length.

---

## Pattern to Remember

```text
need[] = frequency of each char required by p; required = total chars needed
for right in [0, len(s)):
  have[s[right]]++; if have <= need for this char: formed++
  while formed == required:
    record window [left, right] if smaller than best so far
    have[s[left]]--; if that drops below need: formed--
    left++
```

### Key Idea

> **Tracking a capped, per-character-type "satisfied count" avoids ever needing to rescan the window to check validity — `formed == required` is an O(1) check that's incrementally maintained, which is what keeps the whole sliding window at O(n) instead of O(n²).**
