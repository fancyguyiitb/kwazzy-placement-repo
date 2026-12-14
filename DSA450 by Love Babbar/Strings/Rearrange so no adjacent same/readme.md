# Rearrange String So No Two Adjacent Characters Are Same

## Problem

Given a string `s`, determine whether it's **possible** to rearrange its characters so that no two adjacent characters are the same.

Examples:

```text
s = "aab" → true    (e.g. "aba")
s = "aaab" → false  (3 a's need at least 2 separators, but only 1 other character exists)
s = "aa" → false    (only one character type, can't avoid "aa")
```

---

## Intuition

The greedy strategy: repeatedly place the **two currently most frequent** characters next to each other. Using both of the two most-common characters at every step spreads out the most "dangerous" (hardest to place) characters as early and as evenly as possible, minimizing the risk of running out of "other" characters to separate a large remaining count later. A **max-heap keyed by frequency** gives `O(log k)` access to "the current most frequent character" (`k` = number of distinct characters).

If this greedy process ever finishes with **more than one occurrence** of a single character left over and nothing else to interleave it with, no valid arrangement exists.

---

## Approach

1. Count each character's frequency into `freq`.
2. Push every `(frequency, character)` pair into a max-heap `pq` (ordered by frequency, since `pair`'s default comparison compares the first element first).
3. While at least 2 distinct character types remain in `pq`:
   - Pop the two most frequent, `(freq1, ch1)` and `(freq2, ch2)`.
   - "Place" one occurrence of each (conceptually adjacent in the arrangement being built) — decrement both frequencies.
   - Push each back onto the heap if it still has occurrences remaining (`freq > 0`).
4. **After the loop**, since each iteration pops exactly 2 distinct types and only pushes back what's left, the loop's own exit condition (`pq.size() > 1` becoming false) guarantees **at most one** distinct character type can remain in `pq`. If that one remaining character still has `frequency > 1`, there's nothing left to interleave it with — return `false`.
5. Otherwise, a valid arrangement exists — return `true`.

---

## Code

```cpp
class Solution {
  public:
    // Greedy: repeatedly place the two currently-most-frequent characters next to each other,
    // decrement their counts, and push them back if any occurrences remain. Since each iteration
    // pops exactly 2 distinct character types and pushes back only those still remaining, the loop
    // condition `pq.size() > 1` guarantees at most ONE distinct character type is ever left over
    // once it exits — so checking just pq.top() afterward (not the whole queue) is sufficient.
    bool canRearrange(string& s) {
        unordered_map<char, int> freq;
        for(char ch : s)
            freq[ch]++;
            
        // priority_queue<pair<int,char>> is a max-heap ordered by frequency first (pair's default
        // comparison), so pq.top() always gives the currently most frequent remaining character
        priority_queue<pair<int, char>> pq;
        for(auto it : freq)
            pq.push({it.second, it.first});
        
        vector<char> ans; // builds a valid arrangement as a side effect, though only feasibility (the bool) is returned
        while(pq.size() > 1) {
            char ch1 = pq.top().second;
            int freq1 = pq.top().first;
            pq.pop();
            char ch2 = pq.top().second;
            int freq2 = pq.top().first;
            pq.pop();
            
            ans.push_back(ch1); freq1--;
            ans.push_back(ch2); freq2--;
            
            if(freq1 > 0)
                pq.push({freq1, ch1});
                
            if(freq2 > 0)
                pq.push({freq2, ch2});
        }
        
        //if an element still reamins in pq, its freq must be 1: if it were >1, that many leftover
        //occurrences of the SAME character would have to sit adjacent to each other at the end,
        //since there's no other character type left to interleave with
        if(!pq.empty()) 
            if(pq.top().first != 1)
                return false;
                
        return true;
    }
};
```

---

## Example

Consider `s = "aaab"` (`a`:3, `b`:1 — expected: `false`, 3 `a`'s need at least 2 separators, only 1 available):

```text
freq = {a:3, b:1}, pq = [(3,a), (1,b)]

pq.size()=2 > 1: pop (3,a), pop (1,b)
  place 'a','b'; freq1=2, freq2=0
  freq1>0 -> push (2,a); freq2==0 -> not pushed
  pq = [(2,a)]

pq.size()=1, loop ends

pq not empty, pq.top().first = 2 != 1 -> return false
```

`canRearrange("aaab")` returns **false**.

Contrast with `s = "aab"` (`a`:2, `b`:1 — expected: `true`, e.g. `"aba"`):

```text
freq = {a:2, b:1}, pq = [(2,a), (1,b)]

pq.size()=2 > 1: pop (2,a), pop (1,b)
  place 'a','b'; freq1=1, freq2=0
  freq1>0 -> push (1,a); freq2==0 -> not pushed
  pq = [(1,a)]

pq.size()=1, loop ends

pq not empty, pq.top().first = 1 == 1 -> condition false, don't return false
return true
```

`canRearrange("aab")` returns **true**.

---

## Complexity

- **Time:** `O(n + k log k)` — `O(n)` to count frequencies, `O(k log k)` for the heap operations across all iterations, where `k` is the number of distinct characters (bounded by the alphabet size).
- **Space:** `O(k)` for the frequency map and heap.

---

## Pattern to Remember

```text
build max-heap of (frequency, char)
while >=2 distinct chars remain:
  pop the 2 most frequent, use one of each, decrement, push back if still > 0
after the loop, at most 1 char type remains — feasible iff its remaining count is <= 1
```

### Key Idea

> **Repeatedly pairing off the two currently-most-common items is the standard greedy pattern for "spread out the scarcest resource as early as possible" problems — it's optimal because holding back the most frequent items only makes them harder to place later, never easier.**
