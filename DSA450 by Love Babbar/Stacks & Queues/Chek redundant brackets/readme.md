# Check for Redundant Brackets

## Problem

Given a valid mathematical expression string containing operators `+ - * /`, operands, and parentheses, check whether it contains **redundant brackets**.

Brackets are redundant if a pair of parentheses does **not enclose any operator**.

Examples:

```text
"((a+b))"     → true   (outer brackets do nothing)
"(a+(b)/c)"   → false
"(a+b*(c-d))" → false
"(a)"         → true   (no operator inside)
```

---

## Intuition

When we see a closing `)`, everything between it and the matching `(` should contain at least one operator.

If we pop back to `(` and never saw `+ - * /`, those brackets are useless → redundant.

Use a **stack** to remember recent `(` and operators.

---

## Approach

Traverse the expression:

1. If `(` or an operator → push onto the stack.
2. If `)`:
   - Assume `redundant = true`.
   - Pop until `(`:
     - If any operator is found → `redundant = false`.
   - Pop the `(`.
   - If still `redundant` → return `true`.
3. If the whole string is scanned with no redundant pair → return `false`.

Operands can be ignored; only brackets and operators matter.

---

## Code

```cpp
class Solution {
  public:
    bool checkRedundancy(string &s) {
        stack<char> st;

        for(char ch : s) {
            if(ch == '(' || ch == '+' || ch == '-' ||
               ch == '/' || ch == '*')
                st.push(ch);

            else if(ch == ')') {
                bool redundant = true;

                while(!st.empty() && st.top() != '(') {
                    char top = st.top(); st.pop();
                    if(top == '+' || top == '-' ||
                       top == '/' || top == '*')
                        redundant = false;
                }

                if(!st.empty())
                    st.pop(); // remove '('

                if(redundant)
                    return true;
            }
        }

        return false;
    }
};
```

---

## Example

Consider:

```text
s = "((a+b))"
```

Processing:

```text
( → push
( → push
+ → push
) → pop '+' (operator found) → pop '(' → not redundant
) → stack top is '(' immediately → no operator → redundant
```

Result → **true**.

---

## Complexity

- **Time:** `O(n)` — each character is pushed/popped at most once.
- **Space:** `O(n)` — stack of brackets and operators.

---

## Pattern to Remember

```text
See ')'
   ↓
Pop until '('
   ↓
Did we see an operator?
   /            \
 yes            no
  ↓              ↓
OK           REDUNDANT
```

### Key Idea

> **A useful pair of brackets must wrap an operator → check that on every `)`.**
