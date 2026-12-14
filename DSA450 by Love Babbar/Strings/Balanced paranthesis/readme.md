# Balanced Parentheses

## Problem

Given a string `s` containing only the bracket characters `(`, `)`, `{`, `}`, `[`, `]`, determine whether it's **balanced** — every opening bracket has a matching closing bracket of the same type, in the correct nested order.

Examples:

```text
s = "()[]{}" → true
s = "(]"      → false   (mismatched types)
s = "([)]"    → false   (wrong nesting order, even though each type has a partner)
s = "{[]}"    → true
```

---

## Intuition

Brackets must close in the **reverse order** they were opened — the most recently opened bracket must be the next one closed. That "most recent, first out" behavior is exactly what a **stack** models: push every opening bracket, and when a closing bracket appears, it must match whatever's currently on **top** of the stack (the most recently opened, still-unclosed bracket). If it doesn't match — or there's nothing on the stack to match against — the string isn't balanced.

---

## Approach

1. `st` — an empty stack of characters.
2. Scan each character `ch` of `s`:
   - If `ch` is an opening bracket (`(`, `{`, `[`), push it.
   - Otherwise (`ch` is a closing bracket):
     - If the stack is empty, there's nothing open to match this closer — return `false`.
     - Otherwise, check whether `ch` matches the type on top of the stack (`)` with `(`, `}` with `{`, `]` with `[`). If it matches, pop it (that pair is now resolved). If it doesn't match, return `false` — this is what catches wrong nesting order, e.g. `"([)]"` (the `)` shows up while `[` is on top, which doesn't match).
3. After scanning every character, return `st.empty()` — if anything is still on the stack, some opening bracket was never closed, so the string isn't balanced.

---

## Code

```cpp
class Solution {
  public:
    // Stack-based matching: an opening bracket is remembered until its closer shows up. A closer
    // is only valid if it matches whatever opener is currently "most recently still open" (the top
    // of the stack) — that's exactly what makes nesting order matter, e.g. "([)]" is rejected even
    // though every bracket type individually has a matching partner somewhere in the string.
    bool isBalanced(string& s) {
        stack<char> st;

        for(char ch : s) {
            //if opening bracket, push to stack
            if(ch == '(' || ch == '{' || ch == '[') {
                st.push(ch);
            }

            else {
                //check if stack is empty or not, if empty return false
                //(a closing bracket with nothing open to match it can never be valid)
                if(st.empty()) {
                    return false;
                }

                //check if closing bracket matches the top of stack, if not return false
                char top = st.top();
                if((ch ==')' && top == '(') || (ch == '}' && top == '{') || (ch == ']' && top == '[')) {
                    st.pop();
                }
                else {
                    return false;
                }
            }
        }
        // after processing every character, any brackets still on the stack were opened but never
        // closed — the string is only balanced if none remain
        return st.empty();
    }
};
```

---

## Example

Consider `s = "([)]"` (expected: `false`, wrong nesting order):

```text
'(' -> push -> stack=['(']
'[' -> push -> stack=['(', '[']
')' -> closer; stack top='[' -> ')' matches '(' but top is '[' -> mismatch -> return false
```

`isBalanced` returns **false**.

Contrast with `s = "{[]}"` (expected: `true`):

```text
'{' -> push -> stack=['{']
'[' -> push -> stack=['{','[']
']' -> closer; top='[' -> matches -> pop -> stack=['{']
'}' -> closer; top='{' -> matches -> pop -> stack=[]

end of string, stack empty -> true
```

`isBalanced` returns **true**.

---

## Complexity

- **Time:** `O(n)` — single pass over `s`, each character pushed/popped at most once.
- **Space:** `O(n)` worst case for the stack (e.g. a string of all opening brackets).

---

## Pattern to Remember

```text
for ch in s:
  opening bracket: push
  closing bracket:
    if stack empty: false (nothing to match)
    if top doesn't match ch's type: false (wrong nesting)
    else: pop
after the loop: balanced iff stack is empty (no unclosed openers left)
```

### Key Idea

> **Whenever "most recently opened, must be closed first" matters, reach for a stack — it's the exact data structure that models that ordering constraint, turning what could look like a complex nesting-validation problem into a simple push/match/pop scan.**
