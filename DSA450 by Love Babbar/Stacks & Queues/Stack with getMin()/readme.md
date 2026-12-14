# Special Stack — Get Minimum in O(1)

## Problem

Design a stack that supports the normal stack operations:

- `push(x)`
- `pop()`
- `peek()`
- `isEmpty()`

and additionally supports:

- `getMin()` → return the minimum element currently present in the stack.

The important requirement is that `getMin()` should work in **O(1)** time.

---

## Intuition

A normal stack only stores:

```text
value
```

Instead, store a pair:

```cpp
{value, minimum_so_far}
```

For every element, the second value stores the **minimum element from the bottom of the stack up to that element**.

For example, pushing:

```text
5 → 3 → 7 → 2
```

creates:

```text
value    min_so_far

  2          2
  7          3
  3          3
  5          5
```

Therefore, the minimum of the entire stack is always:

```cpp
st.top().second
```

So `getMin()` becomes **O(1)**.

---

## Push

When inserting `x`:

```cpp
int minVal = st.empty()
             ? x
             : min(x, st.top().second);
```

If the stack is empty, `x` itself is the minimum.

Otherwise, compare `x` with the minimum stored at the previous top.

Then store:

```cpp
st.push({x, minVal});
```

---

## Pop

Nothing special is required during `pop()`.

The minimum information is already stored in every stack entry.

When the top is removed, the new top automatically contains the correct minimum for the remaining stack.

---

## Example

Suppose we push:

```text
5
3
7
2
```

The stack becomes:

```text
       ┌─────────────┐
top →  │ 2 , min = 2 │
       ├─────────────┤
       │ 7 , min = 3 │
       ├─────────────┤
       │ 3 , min = 3 │
       ├─────────────┤
       │ 5 , min = 5 │
       └─────────────┘
```

Therefore:

```cpp
getMin() → 2
```

Now pop `2`.

The new top is:

```text
7 , min = 3
```

So:

```cpp
getMin() → 3
```

No traversal is required.

---

## Code

```cpp
class SpecialStack {
    stack<pair<int, int>> st;

public:

    SpecialStack() {
        // Stack is automatically initialized.
    }

    void push(int x) {
        int minVal;

        if(st.empty())
            minVal = x;
        else
            minVal = min(x, st.top().second);

        st.push({x, minVal});
    }

    void pop() {
        if(st.empty())
            return;

        st.pop();
    }

    int peek() {
        if(st.empty())
            return -1;

        return st.top().first;
    }

    bool isEmpty() {
        return st.empty();
    }

    int getMin() {
        if(st.empty())
            return -1;

        return st.top().second;
    }
};
```

---

## Why `pair<int, int>`?

Each stack entry contains:

```cpp
{actualValue, minimumSoFar}
```

For example:

```cpp
{7, 3}
```

means:

```text
Actual value = 7
Minimum among all elements up to this point = 3
```

This lets us answer `getMin()` directly from the top.

---

## Complexity

| Operation | Complexity |
|---|---:|
| `push()` | `O(1)` |
| `pop()` | `O(1)` |
| `peek()` | `O(1)` |
| `isEmpty()` | `O(1)` |
| `getMin()` | `O(1)` |

Extra space:

```text
O(n)
```

because each element stores both its value and the minimum-so-far.

---

## Pattern to Remember

> **Store the minimum-so-far alongside every stack element.**

```text
{value, min_so_far}
```

Then:

```cpp
getMin() = st.top().second;
```

The key idea is that **we precompute the minimum at push time**, so we never need to scan the stack later.