# Second Most Frequent Word

## Problem

Given an array of strings `arr`, find the **frequency count** of the second-most-frequent distinct word (i.e. the second-largest value among all the distinct word-occurrence counts). Return `-1` if there's fewer than 2 distinct frequency values (e.g. all words tie at the same frequency, or the array has fewer than 2 elements).

> **Note:** despite the problem's name, this implementation returns the second-highest **frequency count** (an `int`), not the word itself. If the actual second-most-frequent word (as a `string`) is what's needed, the function would need to be rewritten to track the word alongside its count.

Examples:

```text
arr = ["a", "a", "b", "b", "b", "c"] → 2   (b:3 is most frequent, a:2 is second-most)
arr = ["a", "a", "b", "b"] → -1            (a:2 and b:2 tie — no second distinct frequency exists)
```

---

## Intuition

Count each word's frequency, then find the **top 2 distinct values** among those frequency counts in a single pass — the standard "track the two largest values seen so far" pattern. The subtlety is making this **order-independent**: if a smaller frequency happens to be processed before the true largest one, it might get temporarily (and incorrectly) placed into `second`. The fix is in how `first` is updated: whenever a *new* largest value (`freq > first`) is found, the *old* `first` gets correctly demoted down into `second` before `first` is overwritten — so a stale `second` value never survives past the point where the true largest value shows up.

---

## Approach

1. **Base case**: if `arr` has 0 or 1 elements, there can't be two distinct frequencies — return `-1`.
2. Count each word's occurrences into a hash map `mp`.
3. Scan every `(word, frequency)` entry, tracking `first` (largest frequency seen) and `second` (second-largest distinct frequency seen), both starting at `INT_MIN`:
   - If `freq > first`: a new largest value has appeared. Demote the old `first` into `second`, then update `first = freq`.
   - Else if `freq < first && freq > second`: this frequency isn't the largest, but it beats the current `second` — update `second = freq`.
4. If `second` is still `INT_MIN` after the scan, no second distinct frequency value exists (e.g. every word shares the same frequency) — return `-1`.
5. Otherwise, return `second`.

---

## Code

```cpp
class Solution {
  public:
    // NOTE: despite the "Second Most Frequent Word" problem name, this returns the FREQUENCY
    // (occurrence count) of the second most frequent distinct word, not the word itself.
    int secFrequent(vector<string> &arr) {
        //base case
        if(arr.size() == 0 || arr.size() == 1)
            return -1;
            
        unordered_map<string, int> mp;
        for(string s : arr) 
            mp[s]++;
            
        int first = INT_MIN, second = INT_MIN;
        
        // Standard single-pass "track top 2 distinct values" pattern. Order-independent: even if a
        // smaller frequency is mistakenly assigned to `second` before the true largest frequency is
        // seen, the `freq > first` branch correctly demotes the old `first` down into `second` once
        // that larger value does arrive, so the final result doesn't depend on iteration order.
        for(auto it : mp) {
            int freq = it.second;
            
            if(freq > first) {
                second = first;
                first = freq;
            }
                
            // only update `second` here if this freq wasn't just consumed by the branch above
            // (i.e. it's a genuinely different, smaller-than-first value) and it beats the current second
            if(freq < first && freq > second)
                second = freq;
        }
        
        // second stays INT_MIN only if every word shares the exact same frequency (no second
        // distinct frequency value exists at all), or the map somehow has fewer than 2 entries
        if(second == INT_MIN)
            return -1;
        
        return second;
    }
};
```

---

## Example

Consider `arr = ["a", "a", "b", "b", "b", "c"]` (`a`:2, `b`:3, `c`:1), assuming an iteration order of `b, a, c` (hash map order is unspecified, but the result doesn't depend on it):

```text
first=-INF, second=-INF

it=(b,3): 3 > -INF -> second=-INF, first=3
          3 < 3? no -> skip second-update branch

it=(a,2): 2 > 3? no
          2 < 3 && 2 > -INF -> true -> second=2

it=(c,1): 1 > 3? no
          1 < 3 && 1 > 2? false (1>2 is false) -> skip
```

`secFrequent` returns **2** — the frequency of `"a"`, the second-most-frequent word.

Now `arr = ["a", "a", "b", "b"]` (`a`:2, `b`:2 — tied):

```text
it=(a,2): 2 > -INF -> second=-INF, first=2
it=(b,2): 2 > 2? no (not strictly greater)
          2 < 2? no -> skip

second is still -INF -> return -1
```

`secFrequent` returns **-1** — both words tie at frequency 2, so there's no distinct second frequency value.

---

## Complexity

- **Time:** `O(n)` — `O(n)` to build the frequency map, `O(k)` to scan it (`k` = number of distinct words, `k <= n`).
- **Space:** `O(k)` for the frequency map.

---

## Pattern to Remember

```text
first = second = -INF
for freq in distinct frequency values:
  if freq > first: second = first; first = freq
  else if freq < first and freq > second: second = freq
return second (or -1 if it never got set)
```

### Key Idea

> **"Track the top 2 values in one pass" only works correctly if a new maximum properly demotes the old maximum into second place — skipping that demotion step is a common bug in this pattern, since without it, an early smaller value can get permanently (and wrongly) stuck in the "second" slot.**
