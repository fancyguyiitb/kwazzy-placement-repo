# Delete Middle Element of a Stack

## Problem

Delete the **middle** element of a stack without using any other data structure (recursion / temporary variables only).

Middle index for size `n` is `n / 2` (0-based from the top while recursing downward).

Examples:

```text
stack (top → bottom): 1 2 3 4 5
middle index = 5/2 = 2 → delete 3
result: 1 2 4 5

stack: 1 2 3 4
middle = 4/2 = 2 → delete 3
result: 1 2 4
```

---

## Intuition

We can only access the top. So:

1. Pop elements while counting how deep we are.
2. When `count == size/2`, pop that element (the middle) and stop going deeper.
3. While returning, push the held elements back.

Recursion acts as the temporary storage.

---

## Approach

1. `deleteMid(s)` calls `solve(s, 0, s.size())`.
2. In `solve`:
   - If `count == size/2` → `s.pop()` and return.
   - Else pop `top`, recurse with `count + 1`, then push `top` back.

---

## Code

```cpp
class Solution {
  public:
    void deleteMid(stack<int>& s) {
        int size = s.size();
        solve(s, 0, size);
    }

    void solve(stack<int> &s, int count, int size) {
        if(count == size / 2) {
            s.pop();
            return;
        }

        int top = s.top();
        s.pop();
        solve(s, count + 1, size);
        s.push(top);
    }
};
```

---

## Example

```text
s = [1,2,3,4,5], size=5, middle count=2

count0: hold 1
count1: hold 2
count2: pop 3  ← middle deleted
push 2
push 1

result = [1,2,4,5]
```

---

## Complexity

- **Time:** `O(n)` — visit each element at most once going down and up.
- **Space:** `O(n)` — recursion stack.

---

## Pattern to Remember

```text
count from top
      ↓
count == n/2 ?
   /        \
 yes        no
  ↓          ↓
 POP     hold top → go deeper → restore
```

### Key Idea

> **Use recursion as temporary storage to reach the middle, delete it, then rebuild the stack.**
