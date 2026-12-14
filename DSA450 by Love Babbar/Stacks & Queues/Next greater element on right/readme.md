# Next Greater Element

## Problem

Given an array `arr`, for every element find the **next greater element** to its right.

If there is no greater element to the right, return `-1`.

Example:

```text
Input:
[1, 3, 2, 4]

Output:
[3, 4, 4, -1]
```

For each element:

```text
1 → 3
3 → 4
2 → 4
4 → -1
```

---

## Intuition

A brute-force solution would check every element to the right:

```text
For every arr[i]:
    scan i+1, i+2, ...
    find first element > arr[i]
```

This takes `O(n²)` time.

We can optimize this using a **monotonic stack**.

The key idea:

> Process the array from **right to left**, because we are looking for elements to the right.

The stack stores elements that are potential next greater elements.

---

## Why Do We Pop Elements?

Suppose:

```text
arr[i] = 5
```

and the stack contains:

```text
8
6
```

If the top is:

```text
6
```

then `6` cannot be the answer for `5` because `6 > 5`, so actually it **can** be the answer.

But if:

```text
arr[i] = 7
```

then:

```text
6 <= 7
```

so `6` can never be the next greater element for `7`.

Therefore:

```cpp
while(!st.empty() && st.top() <= arr[i])
    st.pop();
```

removes all elements that cannot possibly be the next greater element.

After popping:

```text
stack.top()
```

is the **nearest greater candidate**.

---

## Why Does the Stack Give the "Next" Greater Element?

We process from right to left.

Therefore, elements closer to `arr[i]` are encountered before elements farther away.

After removing elements that are too small, the top of the stack represents the closest remaining greater element.

So:

```cpp
ans[i] = st.top();
```

gives the next greater element.

---

## Example

Consider:

```text
arr = [1, 3, 2, 4]
```

Process from right to left.

### `4`

Nothing is to its right:

```text
ans[3] = -1
stack = [4]
```

### `2`

Top is `4`.

```text
4 > 2
```

Therefore:

```text
ans[2] = 4
```

Push `2`.

```text
stack = [4, 2]
```

### `3`

Top is `2`:

```text
2 <= 3
```

Pop it.

Now top is `4`:

```text
4 > 3
```

Therefore:

```text
ans[1] = 4
```

Push `3`.

```text
stack = [4, 3]
```

### `1`

Top is `3`:

```text
3 > 1
```

Therefore:

```text
ans[0] = 3
```

Final:

```text
[3, 4, 4, -1]
```

---

## Code

```cpp
class Solution {
public:
    vector<int> nextLargerElement(vector<int>& arr) {

        int n = arr.size();

        vector<int> ans(n, -1);

        stack<int> st;

        for(int i = n - 1; i >= 0; i--) {

            // Remove elements that cannot be
            // the next greater element.
            while(!st.empty() && st.top() <= arr[i])
                st.pop();

            // Top is the nearest greater element.
            if(!st.empty())
                ans[i] = st.top();

            // Current element becomes a candidate
            // for elements to its left.
            st.push(arr[i]);
        }

        return ans;
    }
};
```

---

## Why Does Each Element Get Pushed and Popped Once?

Every element:

- is pushed into the stack exactly once.
- can be popped at most once.

Therefore, although there is a `while` loop inside the `for` loop, the total number of stack operations is `O(n)`.

Hence:

```text
Time:  O(n)
Space: O(n)
```

---

## Monotonic Stack Pattern

This is a classic **Monotonic Stack** problem.

For Next Greater Element:

```text
Traverse from RIGHT → LEFT

For current element:
    Remove all elements <= current
    Top = next greater element
    Push current
```

The important line to remember:

```cpp
while(!st.empty() && st.top() <= arr[i])
    st.pop();
```

We're eliminating elements that are **useless as future answers**.

---

## Common Mistake

Do not use:

```cpp
while(st.top() < arr[i])
```

You need:

```cpp
while(st.top() <= arr[i])
```

because an element equal to the current element is **not greater**.

For example:

```text
arr = [5, 5, 7]
```

The next greater element of the first `5` is `7`, not the second `5`.

---

## Pattern to Remember

> **Next Greater → traverse from right, maintain a decreasing monotonic stack, pop everything that isn't greater.**

```text
Current x
   ↓
Pop while top <= x
   ↓
Top = Next Greater
   ↓
Push x
```