# Reorganize String

## Problem

Given a string `s`, rearrange its characters so that **no two adjacent characters are the same**. Return any valid rearrangement, or `""` if it's impossible.

Examples:

```text
s = "aab" → "aba"
s = "aaab" → ""   (impossible)
```

---

## Intuition

To avoid adjacent duplicates, you want to keep placing the **most frequent remaining character** — but never the same one twice in a row. Greedily picking the two most frequent distinct characters at each step and alternating them naturally spaces out repeats as much as possible.

"Most frequent so far" that changes as we consume characters → **max heap** keyed by frequency.

If a character's frequency exceeds `⌈n/2⌉`, no arrangement can separate all its occurrences — it's impossible.

---

## Approach

1. Count frequency of each character with a hash map.
2. Push `(freq, char)` pairs into a **max heap** (`priority_queue<pair<int,char>>`, which orders by the pair's first element by default).
3. While the heap has **more than one** distinct character left:
   - Pop the top two (highest frequency) — `(freq1, ch1)` and `(freq2, ch2)`.
   - Append both to the answer, decrement each frequency.
   - Push back whichever still has `freq > 0`.
   - Popping two *different* characters each round is what guarantees no two adjacent characters in `ans` are equal.
4. After the loop, at most one character remains in the heap:
   - If its frequency is `> 1`, it can't be placed without becoming adjacent to itself → return `""`.
   - Otherwise append it (exactly one leftover instance).
5. Return `ans`.

---

## Code

```cpp
class Solution {
  public:
    string reorganizeString(string s) {
        string ans;

        // create a freq map
        unordered_map<char, int> freq;
        for(char ch : s)
            freq[ch]++;

        // create maxheap and store all freqs along with chars
        priority_queue<pair<int, char>> pq;
        for(auto &it : freq)
            pq.push({it.second, it.first});

        while(pq.size() > 1) {
            auto [freq1, ch1] = pq.top(); pq.pop();
            auto [freq2, ch2] = pq.top(); pq.pop();

            ans += ch1; freq1--;
            ans += ch2; freq2--;

            if(freq1 > 0)
                pq.push({freq1, ch1});
            if(freq2 > 0)
                pq.push({freq2, ch2});
        }

        // if pq not empty yet, the last element must have a freq of 1
        if(!pq.empty()) {
            if(pq.top().first > 1)
                return "";

            // else, append that char to the answer
            ans += pq.top().second;
        }

        return ans;
    }
};
```

---

## Example

Consider `s = "aab"`:

```text
freq: a→2, b→1
heap: [(2,a), (1,b)]

pq.size() > 1:
  pop (2,a), pop (1,b)
  ans = "ab", freq1(a)=1, freq2(b)=0
  push (1,a) back      (b is exhausted, not pushed)

pq.size() == 1, loop ends
top = (1,a), freq is 1 (not > 1) → ans += 'a'
```

Answer → **"aba"**.

---

## Complexity

- **Time:** `O(n log c)` — where `c` is the number of distinct characters (heap operations), plus `O(n)` for frequency counting.
- **Space:** `O(c)` — heap and frequency map hold at most one entry per distinct character.

---

## Pattern to Remember

```text
freq map → max heap by frequency
while > 1 distinct chars left:
    pop top 2 → append both → push back leftovers
1 char left:
    freq > 1 → impossible ("")
    freq == 1 → append it
```

### Key Idea

> **Always interleave the two currently-most-frequent characters (max heap) so no character ever repeats back-to-back; impossible only when one character's count exceeds ⌈n/2⌉.**
