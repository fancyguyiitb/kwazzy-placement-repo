# Implement Stack Using a Deque

Implements a stack (LIFO) using a `deque<int>`, taking advantage of the deque's O(1) push/pop at both ends.

## Class: `myStack`

| Member | Description |
|---|---|
| `void push(int x)` | Pushes `x` onto the back of the deque. |
| `void pop()` | Removes the back element (the current top), or does nothing if empty. |
| `int top()` | Returns the back element (the current top), or `-1` if empty. |
| `int size()` | Returns the number of elements in the stack. |

## How it works

The back of the deque always represents the top of the stack, so `push`/`pop`/`top` map directly onto the deque's `push_back`/`pop_back`/`back` operations — no rotation or auxiliary structure needed (unlike a queue-based implementation).

## Complexity

- Time: O(1) for all operations
- Space: O(N)
