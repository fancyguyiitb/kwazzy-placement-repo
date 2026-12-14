# Sort a Stack Using Recursion

## Problem

Sort a stack in **ascending order** (largest on top) using **only recursion** — no extra data structures like another stack/array for sorting.

Examples:

```text
Input stack (top → bottom):  3 1 4 2
Sorted    (top → bottom):  4 3 2 1
```

---

## Intuition

Same idea as **insertion sort**, but recursive:

1. Pop the top.
2. Recursively sort the remaining stack.
3. Insert the popped element back into its **correct sorted position**.

Inserting into a sorted stack also needs recursion: keep popping until the right place is found, then push everything back.

---

## Approach

### `sortStack(st)`

1. Base: empty stack → return.
2. Pop `top`.
3. `sortStack(st)` on the rest.
4. `sortedInsert(st, top)`.

### `sortedInsert(st, x)`

1. If stack is empty **or** `st.top() < x` → push `x` (ascending with largest on top).
2. Else pop `top`, recursively insert `x`, then push `top` back.

---

## Code

```cpp
class Solution {
  public:
    void sortStack(stack<int> &st) {
        if(st.empty())
            return;

        int top = st.top(); st.pop();
        sortStack(st);
        sortedInsert(st, top);
    }

    void sortedInsert(stack<int> &st, int x) {
        if(st.empty() || st.top() < x) {
            st.push(x);
            return;
        }

        int top = st.top(); st.pop();
        sortedInsert(st, x);
        st.push(top);
    }
};
```

---

## Example

```text
st = [3, 1, 4]  (top = 4)

pop 4 → sort [3,1]
pop 1 → sort [3]
pop 3 → sort []
insert 3 → [3]
insert 1 → top 3 > 1 → pop 3, push 1, push 3 → [1,3]
insert 4 → top 3 < 4 → push 4 → [1,3,4]
```

Top is largest → sorted.

---

## Complexity

- **Time:** `O(n²)` — each insert may scan the whole stack.
- **Space:** `O(n)` — recursion call stack.

---

## Pattern to Remember

```text
sortStack:
  pop top
  sort rest
  sorted-insert top back

sortedInsert(x):
  while top >= x → hold tops aside
  push x
  restore held tops
```

### Key Idea

> **Recursively sort the rest, then insert the top into the already-sorted stack (insertion sort on a stack).**
