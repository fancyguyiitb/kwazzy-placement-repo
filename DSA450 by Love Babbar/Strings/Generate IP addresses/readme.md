# Generate (Restore) IP Addresses

## Problem

Given a string `s` of digits, find every way to insert 3 dots into it to form a valid IPv4 address — 4 octets, each a number from `0` to `255`, with no leading zeros (except the single digit `"0"` itself).

Examples:

```text
s = "25525511135" → ["255.255.11.135", "255.255.111.35"]
s = "0000"         → ["0.0.0.0"]
s = "101023"        → ["1.0.10.23", "1.0.102.3", "10.1.0.23", "101.0.2.3"]
```

---

## Intuition

This is a **backtracking** problem: build the IP address one octet at a time. At each step, try every possible length (`1`, `2`, or `3` digits) for the next octet, check whether that candidate is a valid octet, and if so, recurse to build the rest of the address from where it left off. A complete valid IP address is found exactly when all of `s` has been consumed **and** exactly 4 octets have been formed.

---

## Approach

**`generateIp(s)`:** kicks off `solve(0, 0, "", s, ans)` — start at index `0`, `0` parts formed so far, empty string built so far.

**`solve(index, parts, curr, s, ans)`:**

1. Base case: `index == s.size() && parts == 4` — every character has been used and exactly 4 octets formed. `curr` has a trailing `'.'` from the last octet appended; strip it off and record `curr` as a valid answer.
2. Guard: `parts > 4` — too many octets already, this path is invalid. Return. (This only ever fires one level after `parts` already reached `4` with characters still remaining — that state falls through the base case above and tries one more octet before finally being caught here. Functionally harmless, just one avoidable extra recursive call.)
3. Try every octet length `len` from `1` to `3`:
   - If `index + len` would run past the end of `s`, no more lengths can work from here either — `break` out of the loop.
   - Extract the candidate `part = s.substr(index, len)`.
   - If `isValid(part)`, recurse: advance `index` by `len`, increment `parts`, and append `part + '.'` to `curr`.

**`isValid(part)`:** an octet is valid if:
- Its length is `1` to `3` characters.
- It doesn't have a leading zero, **unless** it's exactly `"0"` (a multi-digit octet starting with `'0'`, like `"01"` or `"00"`, is never valid).
- Its numeric value (via `stoi`) falls in `[0, 255]`.

---

## Code

```cpp
class Solution {
  public:
    vector<string> generateIp(string &s) {
        vector<string> ans;
        solve(0, 0, "", s, ans);
        return ans;
    }
    
    // Backtracking: at each step, try every valid length (1, 2, or 3 digits) for the NEXT octet
    // starting at `index`, and recurse. `curr` accumulates the IP built so far, with a trailing '.'
    // after each octet (stripped off only once a complete 4-octet answer is confirmed).
    void solve(int index, int parts, string curr, string &s, vector<string> &ans) {
        //base case: entire string exhausted and exactly 4 aprts have been created
        if(index == s.size() && parts == 4) {
            //remove trailing '.'
            curr.pop_back();
            //append to answer and return
            ans.push_back(curr);
            return;
        }
        
        //also, if number of parts are greater than 4, path is invalid, so return
        // (in practice this only fires one level after parts already hit 4 with index < s.size(),
        // since that state falls through the base case above and tries one more octet before
        // finally getting pruned here — functionally harmless, just one avoidable extra call)
        if(parts > 4)
            return;
        
        //try all length parts: only 1,2,3 are valid lengths
        for(int len = 1; len <= 3; len++) {
            
            //if new lenth is invalid from current index
            if(index + len > s.size())
                break;
                
            //now check for all lengths
            string part = s.substr(index, len);
            
            if(isValid(part))
                solve(
                    //new length
                    index + len,
                    //increment parts by 1
                    parts + 1,
                    //update current string with part, and add '.'
                    curr + part + '.',
                    s,
                    ans
                    );
        }
    }
    
    // an octet is valid if: 1-3 digits long, no leading zero UNLESS the whole octet is exactly "0",
    // and its numeric value is in [0, 255]
    bool isValid(string part) {
        //length check
        if(part.size() > 3 || part.size() < 1)
            return false;
            
        //leading zeros check: only '0' is allowed
        if(part.size() > 1 && part[0] == '0')
            return false;
        
        //convert number represented by string into integer
        int num = stoi(part);
        
        return num >= 0 && num <= 255;
    }
};
```

---

## Example

Consider `s = "1111"` (expected: `["1.1.1.1"]`, the only valid partition of 4 single digits):

```text
solve(0,0,"",...):
  len=1: part="1", valid -> solve(1,1,"1.",...)
    len=1: part="1", valid -> solve(2,2,"1.1.",...)
      len=1: part="1", valid -> solve(3,3,"1.1.1.",...)
        len=1: part="1", valid -> solve(4,4,"1.1.1.1.",...)
          index(4)==s.size()(4) && parts(4)==4 -> pop trailing '.' -> push "1.1.1.1"
        len=2: index+len=5 > 4 -> break (no more lengths to try)
      len=2,3 at parts=3 level: index+len would exceed s.size()=4 -> break early too
    (similarly, longer lengths at earlier levels also get pruned by the index+len bound)
```

`generateIp("1111")` returns **`["1.1.1.1"]`**.

---

## Complexity

- **Time:** `O(1)` amortized in practice — since IP addresses have exactly 4 octets of at most 3 digits each, the branching factor is bounded by a small constant (at most `3^4 = 81` candidate splits total), independent of the (bounded, since IPv4 addresses are at most 12 digits) input length.
- **Space:** `O(1)` for the recursion depth (at most 4 levels), aside from the output list itself.

---

## Pattern to Remember

```text
solve(index, parts, curr):
  index == len(s) and parts == 4: record curr (minus trailing '.') as an answer
  for len in [1, 3]:
    if index+len exceeds len(s): stop trying longer lengths
    part = s[index : index+len]
    if isValid(part): solve(index+len, parts+1, curr + part + '.')
```

### Key Idea

> **A fixed target structure (exactly 4 parts) turns "insert separators" into a bounded backtracking search — trying every possible length for just the *next* piece, rather than every possible placement of all separators at once, keeps the branching small and the recursion shallow.**
