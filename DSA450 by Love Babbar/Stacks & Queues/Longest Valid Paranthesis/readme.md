# Longest Valid Parentheses

## Problem

Given a string of `(` and `)` only, find the length of the **longest valid (well-formed) parentheses substring**.

Examples:

```text
"(()"     → 2   ("()")
")()())"  → 4   ("()()")
""        → 0
"()(()"   → 2
```

---

## Intuition

We need **lengths of contiguous valid segments**, not just whether the whole string is balanced.

Store **indexes** in a stack, not characters.

- Push index of every `(`.
- On `)`, pop and compute length from the new top (last unmatched index).

Keep a base index `-1` so a valid string starting at index `0` still works.

---

## Approach

1. Push `-1` as the initial base.
2. For each index `i`:
   - If `s[i] == '('` → push `i`.
   - If `s[i] == ')'`:
     - Pop once (try to match an opening).
     - If stack becomes empty → push `i` as the new base (this `)` is unmatched).
     - Else → valid length = `i - st.top()`, update answer.
3. If no valid substring existed → return `0`.

---

## Code

```cpp
class Solution {
  public:
    int maxLength(string& s) {
        stack<int> st;
        st.push(-1); // base for substring starting at 0

        int maxLen = INT_MIN;

        for(int i = 0; i < s.size(); i++) {
            if(s[i] == '(')
                st.push(i);
            else {
                st.pop();

                if(st.empty()) {
                    st.push(i); // new base
                }
                else {
                    maxLen = max(maxLen, i - st.top());
                }
            }
        }

        return maxLen == INT_MIN ? 0 : maxLen;
    }
};
```

---

## Example

Consider:

```text
s = ")()())"
```

Processing:

```text
i=0 ')' → pop -1 → empty → push 0 (base)
i=1 '(' → push 1
i=2 ')' → pop 1 → len = 2-0 = 2
i=3 '(' → push 3
i=4 ')' → pop 3 → len = 4-0 = 4
i=5 ')' → pop 0 → empty → push 5
```

Answer → **4**.

---

## Complexity

- **Time:** `O(n)` — one pass.
- **Space:** `O(n)` — stack of indexes.

---

## Pattern to Remember

```text
Stack stores INDEXES (not chars)
        ↓
'(' → push i
')' → pop
        ↓
Stack empty?
  /        \
yes        no
 ↓          ↓
push i   length = i - top
(as base)
```

### Key Idea

> **Valid length = current index − last unmatched index → stack of indexes.**
