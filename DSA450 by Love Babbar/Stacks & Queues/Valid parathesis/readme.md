# Balanced Parentheses

## Problem

Given a string containing `()`, `{}`, and `[]`, check whether the brackets are **balanced and correctly nested**.

Examples:

```text
"({[]})" → true
"([)]"   → false
"{[}"    → false
```

---

## Intuition

Use a **stack** because brackets follow the **LIFO (Last In, First Out)** pattern.

Whenever we encounter:

- An **opening bracket** → push it onto the stack.
- A **closing bracket** → it must match the most recently opened bracket, i.e. the stack's top.

If it doesn't match, the string is invalid.

At the end, the stack must be empty. If anything remains, there are unmatched opening brackets.

---

## Approach

Traverse the string from left to right.

### Opening bracket

For:

```text
( { [
```

push the character into the stack.

### Closing bracket

For:

```text
) } ]
```

1. If the stack is empty → invalid.
2. Get the top opening bracket.
3. Check whether it matches the current closing bracket.
4. If it matches → pop.
5. Otherwise → invalid.

Finally:

```cpp
return st.empty();
```

If the stack is empty, every opening bracket has been properly closed.

---

## Code

```cpp
class Solution {
public:
    bool isBalanced(string& s) {
        stack<char> st;

        for(char ch : s) {

            // Opening bracket
            if(ch == '(' || ch == '{' || ch == '[') {
                st.push(ch);
            }

            // Closing bracket
            else {
                // No opening bracket available
                if(st.empty())
                    return false;

                char top = st.top();

                // Check matching pair
                if((top == '(' && ch == ')') ||
                   (top == '{' && ch == '}') ||
                   (top == '[' && ch == ']')) {

                    st.pop();
                }
                else {
                    return false;
                }
            }
        }

        // No unmatched opening brackets
        return st.empty();
    }
};
```

---

## Example

Consider:

```text
s = "({[]})"
```

Processing:

```text
( → push '('
{ → push '{'
[ → push '['
] → matches '[' → pop
} → matches '{' → pop
) → matches '(' → pop
```

Stack is empty → **valid**.

For:

```text
s = "([)]"
```

Processing:

```text
( → push '('
[ → push '['
) → top is '['
```

`[` does not match `)` → **invalid**.

---

## Complexity

- **Time:** `O(n)` — each character is processed once.
- **Space:** `O(n)` — in the worst case, all characters are opening brackets.

---

## Pattern to Remember

```text
Opening bracket
      ↓
    PUSH

Closing bracket
      ↓
  Stack empty?
   /       \
 yes       no
 ↓          ↓
false    Check TOP
             ↓
         Matches?
          /    \
        yes    no
         ↓      ↓
        POP   false

End → stack must be empty
```

### Key Idea

> **The most recently opened bracket must be the first one closed → LIFO → Stack.**