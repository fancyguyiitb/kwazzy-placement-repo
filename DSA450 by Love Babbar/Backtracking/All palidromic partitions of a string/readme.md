# All Palindromic Partitions of a String

## Problem

Given a string, find all ways to partition it into one or more substrings such that every substring is a palindrome.

Example:

```text
s = "aab"
→ [["a", "a", "b"], ["aa", "b"]]
```

---

## Intuition

Backtracking: build a partition piece by piece, left to right. At the current position, try every possible length for the *next* piece — from just one character up to the rest of the string — and only continue down that choice if the piece is itself a palindrome. Once the entire string has been consumed, the sequence of pieces built so far is one complete, valid partition.

---

## Approach

**`solve(idx, s, path, ans)`**:

1. Base case: `idx >= s.size()` — every character has been assigned to some piece — record the current `path` as a complete partition.
2. For every `i` from `idx` to the end of the string: if `s[idx..i]` is a palindrome, add it to `path`, recurse with `solve(i+1, ...)` to partition the remainder, then **backtrack** (pop it off `path`) before trying the next length.

**`isPalindrome(s, start, end)`** — standard two-pointer palindrome check.

**`palinParts(s)`** — kicks off `solve(0, s, {}, {})`.

---

## Code

```cpp
class Solution {
  public:
    vector<vector<string>> palinParts(string &s) {
        vector<vector<string>> ans;
        vector<string> path;
        solve(0, s, path, ans);
        return ans;
    }

    // Backtracking: `path` holds the partition built so far. At each index `idx`, try every
    // possible NEXT piece — every substring s[idx..i] for each i from idx to the end — and only
    // recurse into it if that piece is itself a palindrome. Once idx reaches the end of the
    // string, the current path is a complete valid partition.
    void solve(int idx, string &s, vector<string> &path, vector<vector<string>> &ans) {
        if(idx >= s.size()) {
            ans.push_back(path);
            return;
        }

        // Try every possible substring starting at index `idx`
        for(int i = idx; i < s.size(); i++) {
            //if palidnrome, then only go ahead
            if(isPalindrome(s, idx, i)) {
                //push into path
                path.push_back(s.substr(idx, i - idx + 1));

                //recurse for next index
                solve(i + 1, s, path, ans);

                //backtrack by popping the last added substring
                path.pop_back();
            }
        }
    }

    bool isPalindrome(string &s, int start, int end) {
        while(start < end) {
            if(s[start++] != s[end--])
                return false;
        }
        return true;
    }
};
```

---

## Example

Consider `s = "aab"`:

```text
solve(0, path=[]):
  i=0: s[0..0]="a" is palindrome -> path=["a"]
    solve(1, path=["a"]):
      i=1: s[1..1]="a" is palindrome -> path=["a","a"]
        solve(2, path=["a","a"]):
          i=2: s[2..2]="b" is palindrome -> path=["a","a","b"]
            solve(3, ...): idx=3 >= size -> ans += ["a","a","b"]
          pop -> path=["a","a"]
      pop -> path=["a"]
      i=2: s[1..2]="ab" is NOT a palindrome -> skip
    pop -> path=[]
  i=1: s[0..1]="aa" is palindrome -> path=["aa"]
    solve(2, path=["aa"]):
      i=2: s[2..2]="b" is palindrome -> path=["aa","b"]
        solve(3, ...): idx=3 >= size -> ans += ["aa","b"]
      pop -> path=["aa"]
    pop -> path=[]
  i=2: s[0..2]="aab" is NOT a palindrome -> skip
```

`palinParts("aab")` returns **`[["a","a","b"], ["aa","b"]]`**.

---

## Complexity

- **Time:** `O(2^n * n)` worst case — up to `2^n` partitions exist (every position could be a cut point), and each one costs up to `O(n)` to build/copy; palindrome checks add a further `O(n)` factor per check without memoization.
- **Space:** `O(n)` for `path` and the recursion stack, plus `O(total output size)` for `ans`.

---

## Pattern to Remember

```text
solve(idx, path):
  if idx >= s.size(): ans.push(path); return
  for i from idx to s.size()-1:
    if s[idx..i] is palindrome:
      path.push(s[idx..i])
      solve(i+1, path)
      path.pop()   (backtrack)
```

### Key Idea

> **"Partition a string into pieces satisfying some property" is a textbook backtracking shape: at each position, try every possible length for the next piece, recurse into the remainder only when the piece is valid, and undo the choice afterward so every other length gets a fair, independent try.**
