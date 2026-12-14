# Rotate Array by K Steps (Left and Right)

## Problem

Given an array `arr` and an integer `k`, rotate the array **in-place** by `k` steps — either to the **left** (`roatate_array_left_k.cpp`) or to the **right** (`roatate_array_right_k.cpp`).

Examples:

```text
arr = [1, 2, 3, 4, 5], k = 2, left  rotate → [3, 4, 5, 1, 2]
arr = [1, 2, 3, 4, 5], k = 2, right rotate → [4, 5, 1, 2, 3]
```

---

## Intuition

Both use the classic **reversal algorithm** for in-place rotation, achieving `O(1)` extra space (no second array needed). The trick: reversing the *whole* array puts every element into the exact position it needs to end up in after rotation — but doing so also reverses the internal order *within* each of the two logical blocks (the part that moves to the front, and the part that moves to the back). Reversing each of those two blocks individually undoes just that local scrambling, leaving a correctly rotated array.

- **Left rotation by `k`**: the first `k` elements move to the *end*, and the rest move to the *front*. After the whole-array reversal, the block that should end up at the front is the *last* `k` elements (now at the front, in the whole-reversed array, but internally backwards) — so it's the last-`k` block that needs a local re-reversal, along with the first `n-k` block.
- **Right rotation by `k`**: mirror image — the *last* `k` elements move to the front, so it's the first-`k` block (in the whole-reversed array) that corresponds to them and needs local re-reversal, along with the remaining `n-k` block.

Both apply `k = k % n` first so that a `k` larger than the array length wraps around correctly (rotating by `n` is a no-op).

---

## Approach — Left Rotation

1. `k %= n`.
2. Reverse the **entire** array.
3. Reverse the first `n - k` elements (these become the *tail* of the left-rotated result).
4. Reverse the last `k` elements (these become the *head* of the left-rotated result).

## Approach — Right Rotation

1. `k %= n`.
2. Reverse the **entire** array.
3. Reverse the first `k` elements (these become the *head* of the right-rotated result).
4. Reverse the remaining `n - k` elements (these become the *tail* of the right-rotated result).

---

## Code

**Left rotation:**

```cpp
class Solution {
    public:
        // "Reversal algorithm": reversing the whole array puts every element in the position it
        // would end up at after rotation, but each of the two final blocks is itself backwards —
        // reversing each block back undoes just that local reversal, leaving a correct rotation.
        void rotateArrayLeftK(vector<int> &arr, int k) {
            int n = arr.size();
            k = k % n; // Handle cases where k is greater than n
            
            //reverse whole array
            reverse(arr.begin(), arr.end());
            //reverse first n-k elements (these end up as the tail of the left-rotated array)
            reverse(arr.begin(), arr.begin() + n - k);
            //reverse last k elements (these end up as the head of the left-rotated array)
            reverse(arr.begin() + n - k, arr.end());
        }
};
```

**Right rotation:**

```cpp
class Solution {
    public:
        // Mirror image of the left-rotate version (see roatate_array_left_k.cpp): same reversal
        // trick, just splitting the array into a k-sized head block and an (n-k)-sized tail block
        // instead of the other way around, since a right rotation moves the LAST k elements to front.
        void rotateArrayRightK(vector<int> &arr, int k) {
            int n = arr.size();
            k = k % n; // Handle cases where k is greater than n
            reverse(arr.begin(), arr.end()); // revese the entire array
            reverse(arr.begin(), arr.begin() + k); // Reverse the first k elements (become the head)
            reverse(arr.begin() + k, arr.end()); // Reverse the remaining n-k elements (become the tail)
        }
};
```

---

## Example

**Left rotation**, `arr = [1, 2, 3, 4, 5]`, `k = 2`:

```text
reverse whole:            [5, 4, 3, 2, 1]
reverse first n-k=3:      [3, 4, 5 | 2, 1]
reverse last k=2:         [3, 4, 5 | 1, 2]
```

Result: **`[3, 4, 5, 1, 2]`** — matches the expected left rotation by 2.

**Right rotation**, `arr = [1, 2, 3, 4, 5]`, `k = 2`:

```text
reverse whole:            [5, 4, 3, 2, 1]
reverse first k=2:        [4, 5 | 3, 2, 1]
reverse remaining n-k=3:  [4, 5 | 1, 2, 3]
```

Result: **`[4, 5, 1, 2, 3]`** — matches the expected right rotation by 2.

---

## Complexity

- **Time:** `O(n)` — three reversal passes, each `O(n)` in total (the two partial reversals together touch every element exactly once, plus the one full-array reversal).
- **Space:** `O(1)` — rotated entirely in place.

---

## Pattern to Remember

```text
k %= n
reverse(whole array)
reverse(the block of the whole-reversed array that should become the "head")
reverse(the block of the whole-reversed array that should become the "tail")

left rotate by k:  head = last k elements, tail = first n-k elements
right rotate by k: head = first k elements, tail = last n-k elements
```

### Key Idea

> **A rotation is really just two blocks swapping places — reversing the whole array gets both blocks into their correct final positions in one move (at the cost of scrambling each block internally), and reversing each block again is a cheap, in-place way to un-scramble them without needing extra storage.**
