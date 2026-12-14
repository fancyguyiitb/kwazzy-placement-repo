# Insert in the Middle of a Stack

Inserts a new element into the middle of a stack using recursion, without using any auxiliary data structure other than the call stack.

## Class: `Solution`

| Member | Description |
|---|---|
| `void insertAtMiddle(stack<int>& s, int x)` | Computes the stack's current size and kicks off the recursive insertion of `x` at the middle. |
| `void insertAtMiddleHelper(stack<int>& s, int x, int count, int size)` | Recursively pops elements until reaching the middle position, inserts `x`, then restores the popped elements on unwind. |

## How it works

1. `insertAtMiddle()` records the stack's size and calls the helper with `count = 0`.
2. `insertAtMiddleHelper()` recurses: at each step it pops the top element, recurses with `count + 1`, then pushes the popped element back once the recursive call returns.
3. The base case (`count == size / 2`) is reached after popping exactly half the elements; at that point `x` is pushed first, and the rest of the popped elements are pushed back on top of it as the recursion unwinds — placing `x` in the middle.

## Complexity

- Time: O(N)
- Space: O(N) for the recursion stack
