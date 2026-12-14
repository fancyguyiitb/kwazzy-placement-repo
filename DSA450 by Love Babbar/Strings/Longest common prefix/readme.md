# Longest Common Prefix

## Problem

Given an array of strings `strs`, find the **longest common prefix** shared by all of them. Return `""` if there's no common prefix at all.

Examples:

```text
strs = ["flower", "flow", "flight"] → "fl"
strs = ["dog", "racecar", "car"]    → ""
```

---

## Intuition

**Vertical scanning**: instead of comparing strings pairwise, walk down the strings position by position (using `strs[0]` as a reference — any string would work equally well, since a shared prefix has to match *every* string, including whichever one happens to be picked as the reference). At each index `i`, check whether every other string still has the same character at that position. The moment any string disagrees (or is too short to even have an index `i`), the common prefix has ended, and everything matched so far is the answer.

---

## Approach

1. Handle the trivial case: `strs` empty → return `""`.
2. For each index `i` in `strs[0]`:
   - Let `ch = strs[0][i]`.
   - Check every other string `strs[j]` (`j` from `1` to the end): if `i` is out of bounds for `strs[j]` (it's shorter than `i+1` characters), or `strs[j][i] != ch`, the common prefix can't extend to this position — return `ans` immediately (everything accumulated so far).
   - If every string agrees, append `ch` to `ans`.
3. If the loop completes without any disagreement (meaning `strs[0]` itself is a prefix of every other string), return the full `ans`.

---

## Code

```cpp
class Solution {
public:
    // Vertical scanning: walk character-by-character through strs[0] (an arbitrary reference
    // string — any string would work equally well as the reference, since a common prefix must
    // match all of them anyway), and for each position, check whether every OTHER string still
    // agrees at that same index. Stop at the first disagreement (or the first string that's too
    // short to even have that index).
    string longestCommonPrefix(vector<string>& strs) {
        if(strs.empty())
            return "";

        //check if each character of the first string is present in all other strings at the same index
        string ans = "";
        for(int i = 0; i < strs[0].size(); i++) {
            char ch = strs[0][i];

            for(int j = 1; j < strs.size(); j++) {
                // bounds check first (short-circuits before the out-of-bounds strs[j][i] access):
                // a string shorter than i characters can't possibly share this prefix position
                if(i >= strs[j].size() || strs[j][i] != ch)
                    return ans; //if the current character is not present in even one of the strings, return the answer
            }

            ans += ch;
        }

        return ans;
    }
};
```

---

## Example

Consider `strs = ["flower", "flow", "flight"]`:

```text
i=0, ch='f': strs[1][0]='f' ok, strs[2][0]='f' ok -> ans="f"
i=1, ch='l': strs[1][1]='l' ok, strs[2][1]='l' ok -> ans="fl"
i=2, ch='o': strs[1][2]='o' ok, strs[2][2]='i' != 'o' -> return ans="fl"
```

`longestCommonPrefix` returns **"fl"**.

---

## Complexity

- **Time:** `O(S)` where `S` is the sum of all character comparisons performed — worst case `O(n * m)` where `n` is the number of strings and `m` is the length of the shortest string (or the length of the common prefix, whichever ends the scan first).
- **Space:** `O(1)` extra beyond the output string.

---

## Pattern to Remember

```text
for i in [0, len(strs[0])):
  ch = strs[0][i]
  for every other string: if it's too short or disagrees at i, return what's matched so far
  ans += ch
return ans
```

### Key Idea

> **Comparing "down the columns" (one character position across all strings at a time) instead of "across the rows" (one whole string at a time) lets the scan bail out at the very first point of disagreement, without needing to fully compare any pair of strings.**
