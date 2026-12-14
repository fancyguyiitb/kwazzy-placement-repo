# Reverse a Stack Using Recursion

## Problem

Reverse a stack **in place** using recursion only (no extra stack / array for reversal).

Examples:

```text
Input  (top → bottom): 1 2 3 4
Output (top → bottom): 4 3 2 1
```

---

## Intuition

To reverse:

1. Hold the top aside.
2. Recursively reverse the remaining stack.
3. Insert the held element at the **bottom**.

Inserting at the bottom also needs recursion: clear the stack path, push at empty, restore.

---

## Approach

### `reverseStack(st)`

1. Base: empty → return.
2. Pop `top`.
3. `reverseStack(st)`.
4. `insertAtBottom(st, top)`.

### `insertAtBottom(st, x)`

1. If empty → push `x`.
2. Else pop `top`, recurse, push `top` back.

---

## Code

```cpp
class Solution {
  public:
    void reverseStack(stack<int> &st) {
        if(st.empty())
            return;

        int top = st.top();
        st.pop();

        reverseStack(st);
        insertAtBottom(st, top);
    }

    void insertAtBottom(stack<int> &st, int x) {
        if(st.empty()) {
            st.push(x);
            return;
        }

        int top = st.top();
        st.pop();

        insertAtBottom(st, x);
        st.push(top);
    }
};
```

---

## Example

```text
st = [1, 2, 3]  (top = 3)

pop 3 → reverse [1,2]
pop 2 → reverse [1]
pop 1 → reverse []
insertAtBottom 1 → [1]
insertAtBottom 2 → [2,1]
insertAtBottom 3 → [3,2,1]
```

Reversed.

---

## Complexity

- **Time:** `O(n²)` — each insert-at-bottom costs `O(n)`.
- **Space:** `O(n)` — recursion depth.

---

## Pattern to Remember

```text
reverse:
  hold top
  reverse rest
  insert held value at BOTTOM

insertAtBottom:
  empty? push
  else hold tops → insert → restore
```

### Key Idea

> **Reverse = recursively reverse the rest, then put the current top at the bottom.**
