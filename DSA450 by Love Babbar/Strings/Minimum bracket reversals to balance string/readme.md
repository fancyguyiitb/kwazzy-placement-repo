# Minimum Bracket Reversals to Balance a String

## Problem

Given a string `s` containing only `{` and `}`, find the **minimum number of bracket reversals** (flipping a `{` to `}` or vice versa) needed to make it balanced. Return `-1` if it's impossible (odd length).

Examples:

```text
s = "}{{}}{{{" → 3
s = "}}}}"       → 2
```

---

## Intuition

First, **cancel out every matched pair** — anywhere a `{` is immediately (or eventually, once inner pairs are cancelled) followed by a matching `}`, that pair needs no reversal at all. A stack does this naturally: push every `{`; when a `}` arrives, if the top of the stack is a `{`, they cancel (pop it, don't push the `}`) — that's a genuine matched pair. Otherwise, push the `}` too (it can't be matched yet).

Whatever remains on the stack afterward is guaranteed to be a run of unmatched `}`s followed by a run of unmatched `{`s (any other arrangement would have been cancellable). Within a run of the *same* bracket type, **one reversal fixes two of them at once**: flipping one `{` in a run of leftover `{`s into a `}` immediately pairs it with a neighboring `{`, forming a valid `{}`. So the reversals needed for a run of length `open` is `ceil(open / 2)`, and symmetrically `ceil(close / 2)` for the run of leftover `}`s.

---

## Approach

1. **Guard**: odd-length strings can never be balanced (an equal count of `{` and `}` is required) — return `-1`.
2. **Cancel matched pairs** via a stack: for each `{`, push it. For each `}`, pop the stack if its top is `{` (a genuine match); otherwise push the `}` (nothing to match yet).
3. **Count the leftovers**: pop everything remaining off the stack, tallying `open` (leftover `{`s) and `close` (leftover `}`s).
4. Return `ceil(open/2) + ceil(close/2)`, computed as `(open+1)/2 + (close+1)/2` via integer division.

### The bug this fixes

The original condition checked `st.top() == '}'` when processing a `}` — comparing a closing bracket against another closing bracket can never represent a valid matched pair (a match requires an **opening** `{` on top). This was verified with a direct test: the buggy version returned `0` for `"}}}}"` — clearly wrong, since that string isn't balanced at all and needs `2` reversals — and `4` instead of the correct `3` for the classic example `"}{{}}{{{"`. The fix changes the check to `st.top() == '{'`, matching how the stack is actually meant to cancel pairs.

---

## Code

```cpp
class Solution {
  public:
    int countMinReversals(string s) {
        //odd length string cannot be balanced
        if(s.length() % 2 != 0)
            return -1;

        //remove all balanced pairs from the string, and count the remaining unbalanced brackets
        // (e.g. "{{}" reduces to just "{" once its "{}" pair cancels out)

        stack<int> st;
        for(char ch : s) {
            if(ch == '{')
                st.push(ch);

            else {
                // a '}' cancels out with an OPENING '{' on top of the stack (that's what makes a
                // matched pair) — checking st.top() == '}' here was the bug: comparing a closer
                // against another closer can never represent a valid match, so it either always
                // failed to cancel real pairs or (worse) silently never fired the intended check,
                // leaving far too many brackets on the stack (confirmed via brute-force comparison:
                // e.g. the buggy version returned 0 for "}}}}", which is clearly not balanced)
                if(!st.empty() && st.top() == '{')
                    st.pop();

                else
                    st.push(ch);
            }
        }

        // after removing every matched pair, whatever's left on the stack is guaranteed to look
        // like a run of unmatched '}' followed by a run of unmatched '{' (all closers necessarily
        // precede all openers in what remains, since anything else would have been cancellable)
        int open = 0, close = 0;
        while(!st.empty()) {
            if(st.top() == '{')
                open++;
            else
                close++;

            st.pop();
        }

        // each reversal can fix TWO leftover brackets of the same kind at once: flipping one '{'
        // among a leftover run of '{'s into a '}' pairs it with an adjacent leftover '{' (now a
        // valid "{}"), so ceil(open/2) reversals clear all the leftover '{'s, and symmetrically for
        // the leftover '}'s — an odd leftover of one kind needs one extra reversal to pair up
        return (open + 1) / 2 + (close + 1) / 2;
    }
};
```

---

## Example

Consider `s = "}{{}}{{{"` (expected answer `3`):

```text
ch='}': stack empty -> push('}')             st=['}']
ch='{': push                                  st=['}','{']
ch='{': push                                  st=['}','{','{']
ch='}': top='{' -> pop (matched pair)         st=['}','{']
ch='}': top='{' -> pop (matched pair)         st=['}']
ch='{': push                                  st=['}','{']
ch='{': push                                  st=['}','{','{']
ch='{': push                                  st=['}','{','{','{']

leftover (bottom to top): '}', '{', '{', '{'  -> close=1, open=3

answer = (3+1)/2 + (1+1)/2 = 2 + 1 = 3
```

`countMinReversals("}{{}}{{{")` returns **3**.

---

## Complexity

- **Time:** `O(n)` — single pass to build the stack, single pass to count leftovers.
- **Space:** `O(n)` worst case for the stack.

---

## Pattern to Remember

```text
if len(s) is odd: return -1
stack: push '{'; on '}', pop if top is '{' (matched pair), else push '}'
open, close = count of leftover '{' and '}' after popping everything
return ceil(open/2) + ceil(close/2)
```

### Key Idea

> **Cancelling matched pairs first reduces the problem to two independent, same-type runs of leftover brackets — and within a same-type run, one reversal always fixes exactly two brackets at once, which is where the `ceil(count/2)` formula comes from.**
