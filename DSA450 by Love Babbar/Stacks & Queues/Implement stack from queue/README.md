# Implement Stack Using a Queue

Implements a stack (LIFO) using a single `queue<int>`, making `push` the expensive operation so that `pop`/`top` stay O(1).

## Class: `myStack`

| Member | Description |
|---|---|
| `void push(int x)` | Enqueues `x`, then rotates the queue so `x` ends up at the front. |
| `void pop()` | Removes the front element (the current top), or does nothing if empty. |
| `int top()` | Returns the front element (the current top), or `-1` if empty. |
| `int size()` | Returns the number of elements in the stack. |

## How it works

1. `push(x)` enqueues `x` at the back, then dequeues and re-enqueues the `n-1` elements that were already in the queue (where `n` is the new size). This rotation moves `x` to the front, so the most recently pushed element is always at the front — mimicking stack (LIFO) order.
2. Since the newest element is always at the front, `pop()` and `top()` simply operate on `q.front()`.

## Complexity

- Time: `push` O(N), `pop`/`top`/`size` O(1)
- Space: O(N)
