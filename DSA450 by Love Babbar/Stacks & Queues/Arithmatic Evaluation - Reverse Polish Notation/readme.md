# Evaluate Reverse Polish Notation (Arithmetic Evaluation)

## Problem

Evaluate an arithmetic expression given in **Reverse Polish Notation (postfix)**.

Valid operators: `+`, `-`, `*`, `/` (integer division toward zero).

Each operand / operator is a separate token in a string array.

Examples:

```text
["2","1","+","3","*"] → ((2+1)*3) = 9
["4","13","5","/","+"] → (4+(13/5)) = 6
["10","6","9","3","+","-11","*","/","*","17","+","5","+"] → 22
```

---

## Intuition

In postfix, an operator always applies to the **two most recent operands**.

That is exactly **LIFO** → use a stack:

- Number → push.
- Operator → pop two numbers, apply, push result.

---

## Approach

1. Traverse tokens left to right.
2. If token is a number → `st.push(stoi(token))`.
3. If token is an operator:
   - Pop `b` (second operand).
   - Pop `a` (first operand).
   - Push `a ⊕ b`.
4. Final answer is `st.top()`.

Order matters for `-` and `/`: compute `a - b` / `a / b`, not the reverse.

---

## Code

```cpp
class Solution {
  public:
    int evalRPN(vector<string>& tokens) {
        stack<int> st;

        for(auto token : tokens) {
            if(token != "+" && token != "-" &&
               token != "*" && token != "/") {
                st.push(stoi(token));
            }
            else {
                int b = st.top(); st.pop();
                int a = st.top(); st.pop();

                if(token == "+")
                    st.push(a + b);
                else if(token == "-")
                    st.push(a - b);
                else if(token == "*")
                    st.push(a * b);
                else if(token == "/")
                    st.push(a / b);
            }
        }

        return st.top();
    }
};
```

---

## Example

Consider:

```text
tokens = ["2","1","+","3","*"]
```

Processing:

```text
2 → push 2
1 → push 1
+ → pop 1,2 → push 3
3 → push 3
* → pop 3,3 → push 9
```

Answer → **9**.

---

## Complexity

- **Time:** `O(n)` — one pass over tokens.
- **Space:** `O(n)` — stack of operands.

---

## Pattern to Remember

```text
token
  ├─ number  → PUSH
  └─ operator
         ↓
      pop b, pop a
         ↓
      push (a ⊕ b)
```

### Key Idea

> **Postfix operators act on the two latest values → Stack.**
