# Check If Array Is Subset of Another Array

## Problem

Given two arrays `a` and `b`, determine whether `a` is a **subset** of `b` — every element of `a` must appear in `b`, including matching **duplicate counts** (e.g. if `a` contains a value twice, `b` must contain it at least twice too; this is multiset/bag subset, not just set membership).

Examples:

```text
a = [11, 1, 13, 21, 3, 7], b = [11, 3, 7, 1] → false   (b lacks 13 and 21)
a = [1, 2, 4],             b = [1, 2, 3, 4, 5, 6] → true
a = [1, 1, 2],             b = [1, 2, 3] → false   (b only has one 1, but a needs two)
```

---

## Intuition

A naive check using a plain **set** for `b`'s values only tracks *presence*, not *count* — so it would wrongly say `a = [1,1,2]` is a subset of `b = [1,2,3]`, since `1` is "present" in `b`, ignoring that `b` only has one copy while `a` needs two. The fix is a **frequency map**: count how many of each value `b` has, then for every value in `a`, check that at least one unmatched copy remains in `b`'s count and **consume** it (decrement), so a later duplicate in `a` can't reuse the same copy.

---

## Approach

1. Build a frequency map `freq` counting every value's occurrences in `b`.
2. For each value `x` in `a`:
   - If `freq[x] <= 0` (either `x` never appeared in `b`, or every copy of it has already been consumed by earlier elements of `a`), `a` is not a subset — return `false`.
   - Otherwise, `freq[x]--` — this occurrence of `x` in `b` is now "used up" and can't satisfy a future duplicate.
3. If every element of `a` found an available match, return `true`.

---

## Code

```cpp
class Solution {
  public:
    bool isSubset(vector<int> &a, vector<int> &b) {
        // "subset" here means MULTISET subset: every occurrence of a value in `a` needs a matching,
        // not-yet-used occurrence in `b`. A plain set only tracks presence/absence, so e.g.
        // a=[1,1,2], b=[1,2,3] would wrongly count as a subset (b only has one 1, but a needs two)
        // — a frequency map is needed to track and consume how many of each value remain in b.
        unordered_map<int, int> freq;
        for(int x : b) {
            freq[x]++; //count occurrences of each value in b
        }

        for(int x : a) {
            if(freq[x] <= 0) {
                return false; //no remaining unmatched occurrence of x in b
            }
            freq[x]--; //consume one occurrence so it can't be reused for a later duplicate in a
        }
        return true;
    }
};
```

---

## Example

Consider `a = [1, 1, 2]`, `b = [1, 2, 3]` (expected: `false`, since `b` only has one `1`):

```text
freq = {1: 1, 2: 1, 3: 1}

x=1: freq[1]=1 > 0 -> consume -> freq[1]=0
x=1: freq[1]=0 <= 0 -> return false
```

`isSubset` returns **false** — correctly detecting that `b` doesn't have a second `1` to match `a`'s second `1`.

Contrast with `a = [1, 2]`, `b = [1, 2, 3]`:

```text
freq = {1: 1, 2: 1, 3: 1}
x=1: freq[1]=1>0 -> consume -> freq[1]=0
x=2: freq[2]=1>0 -> consume -> freq[2]=0
-> return true
```

---

## Complexity

- **Time:** `O(m + n)` where `m = b.size()`, `n = a.size()` — one pass to build the frequency map, one pass to check and consume.
- **Space:** `O(m)` for the frequency map (bounded by the number of distinct values in `b`).

---

## Pattern to Remember

```text
freq = count of each value in b
for x in a:
  if freq[x] <= 0: return false   (no unmatched copy of x left in b)
  freq[x]--                        (consume it)
return true
```

### Key Idea

> **"Subset" with duplicates means matching *counts*, not just presence — a set can only answer "does this value exist at all," while a frequency map that gets consumed as it's matched correctly enforces that each individual occurrence in `a` needs its own distinct occurrence in `b`.**
