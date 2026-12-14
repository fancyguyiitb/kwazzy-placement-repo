# Two Stacks in an Array

Implements two stacks sharing a single fixed-size array, growing from opposite ends toward each other.

## Class: `twoStacks`

| Member | Description |
|---|---|
| `twoStacks()` | Allocates a 100-element array; `top1` starts at `-1` (grows rightward from the start) and `top2` starts at `size` (grows leftward from the end). |
| `void push1(int x)` | Pushes `x` onto stack 1 if space remains. |
| `void push2(int x)` | Pushes `x` onto stack 2 if space remains. |
| `int pop1()` | Pops and returns the top of stack 1, or `-1` if empty. |
| `int pop2()` | Pops and returns the top of stack 2, or `-1` if empty. |

## How it works

- Stack 1 grows from the left end of the array (`top1` increases from `-1`).
- Stack 2 grows from the right end of the array (`top2` decreases from `size`).
- Before any push, `top2 - top1 > 1` is checked to ensure there's at least one free slot between the two stacks, preventing overlap/overflow.

## Complexity

- Time: O(1) for all operations
- Space: O(size) — a single shared array of fixed capacity (100)
