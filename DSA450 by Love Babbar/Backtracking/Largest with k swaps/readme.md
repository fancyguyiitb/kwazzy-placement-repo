# Find the Largest Number Possible with At Most K Swaps

## Problem

Given a string of digits and an integer `k`, find the largest possible number obtainable by performing **at most** `k` swaps of any two digits in the string.

Example:

```text
s = "129814999", k = 4
→ "999984211"
```

---

## Intuition

A swap can only ever increase the number's value if it moves a **larger** digit to an **earlier** (more significant) position. So the search only ever needs to consider swaps `(i, j)` where `s[j] > s[i]` and `i < j` — any other swap either does nothing useful or actively makes the number smaller. From there, it's exhaustive backtracking: try every such improving swap, track the best result seen across the whole search, and recurse with one fewer swap remaining.

---

## Approach

**`solve(s, k, ans, idx)`**:

1. Base case: `k == 0` — no swaps left, nothing more to try, return.
2. For every `i` from `idx` to the end, and every `j > i`: if `s[j] > s[i]` (this swap would help), perform it.
   - If the resulting `s` is larger than the best `ans` found so far, update `ans`.
   - Recurse with one fewer swap (`k - 1`), continuing from `idx = i + 1` (positions up through `i` are treated as settled for this path).
   - **Backtrack:** undo the swap before trying the next candidate pair.

**`findMaximumNum(s, k)`** initializes `ans = s` (the "do nothing" baseline, since the problem allows *at most* `k` swaps — using fewer is always an option) and kicks off `solve`.

---

## Code

```cpp
class Solution {
  public:
    // Exhaustive backtracking: try every swap that could possibly improve the number (only
    // swaps that bring a LARGER digit further left ever help — a swap bringing a smaller or
    // equal digit leftward can never increase the number), and recursively try using the
    // remaining swap budget starting after the position just fixed.
    string findMaximumNum(string& s, int k) {
        string ans = s;
        solve(s, k, ans, 0);
        return ans;
    }

    // At each recursion level, `idx` is the leftmost position still open to swapping (positions
    // before it have effectively been "locked in" by earlier choices on this path). Tries every
    // pair (i, j) with i >= idx, j > i where s[j] > s[i] — swapping brings a bigger digit to an
    // earlier position, which is the only kind of swap that can ever increase the number's value.
    void solve(string &s, int k, string &ans, int idx) {
        if(k == 0)
            return;

        //generate all possible swaps for the current index, and recursively call the function for the next index
        for(int i = idx; i < s.size(); i++) {
            for(int j = i + 1; j < s.size(); j++) {
                if(s[j] > s[i]) {
                    swap(s[i], s[j]);

                    //update the answer if the current string is greater than the previous answer
                    if(s > ans)
                        ans = s;

                    //recur for the next index, using one fewer swap, continuing from just after
                    //position i (positions up to and including i are considered settled for this path)
                    solve(s, k - 1, ans, i + 1);

                    //backtrack to the previous state
                    swap(s[i], s[j]);
                }
            }
        }
    }
};
```

---

## Example

Consider `s = "1234567"`, `k = 4`:

```text
solve(s="1234567", k=4, idx=0): ans starts at "1234567" (the "use 0 swaps" baseline)
  i=0, j=6: s[6]='7' > s[0]='1' -> swap -> s="7234561" > ans -> ans="7234561"
    solve(s="7234561", k=3, idx=1):
      i=1, j=5: s[5]='6' > s[1]='2' -> swap -> s="7634521" > ans -> ans="7634521"
        solve(s="7634521", k=2, idx=2):
          i=2, j=4: s[4]='5' > s[2]='3' -> swap -> s="7654321" > ans -> ans="7654321"
            solve(s="7654321", k=1, idx=3): no remaining swap can improve a fully
              descending-sorted string -> explores further but finds nothing better
  (the search continues trying every OTHER combination of swaps too, as backtracking always
   does, but none beats "7654321")
```

Across the full exhaustive search, the best result found is **`"7654321"`** — the largest possible arrangement of these digits (fully descending order), reached here in exactly `3` swaps, within the `k=4` budget that the "at most" framing allows.

---

## Complexity

- **Time:** Exponential in the worst case (`O((n^2)^k)`-ish — at each of up to `k` levels, up to `O(n^2)` candidate swaps are tried), since this explores the full space of swap combinations rather than using a greedy shortcut.
- **Space:** `O(k)` recursion depth, plus `O(n)` for the string itself (mutated and restored in place via backtracking).

---

## Pattern to Remember

```text
solve(s, k, idx):
  if k == 0: return
  for i from idx to n-1:
    for j from i+1 to n-1:
      if s[j] > s[i]:
        swap(s[i], s[j])
        ans = max(ans, s)
        solve(s, k-1, i+1)
        swap(s[i], s[j])   (backtrack)
```

### Key Idea

> **Only swaps that move a strictly larger digit to an earlier position can ever improve the result — restricting the search to just `s[j] > s[i]` pairs prunes away every swap that couldn't possibly help, before backtracking even has to explore it.**
