# First Non-Repeating Character in a Stream

## Problem

Given a stream of characters as a string `s`, for **every prefix** of the stream find the **first non-repeating character**.

If no non-repeating character exists for that prefix, append `#`.

Examples:

```text
s = "aabc"
→ "a#bb"

Explanation (prefix by prefix):
"a"    → 'a'
"aa"   → none → '#'
"aab"  → 'b'
"aabc" → 'b'
```

---

## Intuition

We need the **oldest character that still appears only once**.

- A **queue** keeps characters in the order they arrived (FIFO).
- A **frequency map** tells us whether the front is still unique.

If the front has become repeating, pop it and check the next.

---

## Approach

1. Traverse the stream left to right.
2. For each character `ch`:
   - Push it into the queue.
   - Increment `freq[ch]`.
   - While queue front has `freq > 1` → pop it.
3. After cleanup:
   - If queue is non-empty → append `q.front()` to answer.
   - Else → append `#`.

---

## Code

```cpp
class Solution {
  public:
    string firstNonRepeating(string &s) {
        queue<char> q;
        unordered_map<char, int> freq;
        string ans;

        for(char ch : s) {
            q.push(ch);
            freq[ch]++;

            while(!q.empty() && freq[q.front()] > 1)
                q.pop();

            if(!q.empty())
                ans += q.front();
            else
                ans += '#';
        }

        return ans;
    }
};
```

---

## Example

Consider:

```text
s = "aabc"
```

Processing:

```text
a → q=[a], freq[a]=1 → ans="a"
a → q=[a,a], freq[a]=2 → pop until empty → ans="a#"
b → q=[b], freq[b]=1 → ans="a#b"
c → q=[b,c], front b still unique → ans="a#bb"
```

---

## Complexity

- **Time:** `O(n)` — each character enters and leaves the queue at most once.
- **Space:** `O(n)` — queue + frequency map.

---

## Pattern to Remember

```text
New character arrives
        ↓
   push + freq++
        ↓
While front is repeating → POP
        ↓
Queue empty?
  /        \
yes        no
 ↓          ↓
 '#'     front char
```

### Key Idea

> **First non-repeating = oldest unique character → Queue + Frequency map.**
