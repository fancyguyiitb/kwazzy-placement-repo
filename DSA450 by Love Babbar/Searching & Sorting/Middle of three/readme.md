# Middle of Three Numbers

## Problem

Given three integers `a`, `b`, `c`, return the **median** (middle value) of the three, without sorting them into an array.

Examples:

```text
a=3, b=7, c=5 → 5
a=5, b=5, c=10 → 5   (median of [5,5,10] sorted is 5, not 10)
```

---

## Intuition

A value is the median exactly when it lies **between** the other two (inclusive of equality — since with duplicate values, being "between" must allow being equal to one of them, not strictly greater/less than both). Check each of `a` and `b` in turn for whether it lies between the other two; if neither does, `c` must be the median by elimination.

---

## Approach

1. **`a` is the median** if it lies between `b` and `c` — either `b <= a <= c`, or `c <= a <= b` (covers both possible orderings of `b` and `c`). Return `a` if so.
2. **`b` is the median** if it lies between `a` and `c`, checked the same way. Return `b` if so.
3. Otherwise, **`c` is the median** by elimination.

### Bug found and fixed

The comparisons must be **inclusive** (`>=`, `<=`), not strict (`>`, `<`). With strict comparisons, whenever two of the three values are **equal**, neither "a is strictly between b and c" nor "b is strictly between a and c" can ever be true (both conditions require strict inequality on *both* sides) — so the code falls through to `return c`, even when `c` isn't actually the median. Confirmed via brute-force testing over every `(a, b, c)` combination in `[-3, 3]`: the strict-comparison version mismatched the true median in `42` out of `343` cases — e.g. `a=5, b=5, c=10` has a true median of `5` (sorted: `[5,5,10]`), but the buggy version returned `c=10`. Switching to inclusive comparisons matched the true median in every case tested.

---

## Code

```cpp
class Solution {
  public:
    // NOTE: must use >=/<= (inclusive), not strict >/< — with strict comparisons, whenever two of
    // the three values are EQUAL, neither "a is between b,c" nor "b is between a,c" can ever fire
    // (both require strict inequality on both sides), so the code falls through to `return c` even
    // when c isn't the true median. Confirmed via brute-force testing over all (a,b,c) in [-3,3]:
    // the strict-comparison version mismatches the true median in 42/343 cases (e.g. a=5,b=5,c=10
    // has true median 5, but the strict version returns c=10); the inclusive version matches in
    // every case.
    int middle(int a, int b, int c) {
        //if a lies between b and c
        if((a >= b && a <= c) || (a <= b && a >= c))
            return a;
        //if b lies between a and c
        if((b >= a && b <= c) || (b <= a && b >= c))
            return b;
        else
            return c;
    }
};
```

---

## Example

Consider `a=5, b=5, c=10` (expected median: `5`):

```text
a between b,c: (a>=b && a<=c) -> (5>=5 && 5<=10) -> (true && true) -> true -> return a=5
```

`middle(5, 5, 10)` returns **5**.

Consider `a=3, b=7, c=5` (expected median: `5`):

```text
a between b,c: (3>=7 && ...)=false; (3<=7 && 3>=5)=false -> not a
b between a,c: (7>=3 && 7<=5)=false; (7<=3 && ...)=false -> not b
fall through -> return c=5
```

`middle(3, 7, 5)` returns **5**.

---

## Complexity

- **Time:** `O(1)` — a fixed number of comparisons.
- **Space:** `O(1)`.

---

## Pattern to Remember

```text
a is median if (b <= a <= c) or (c <= a <= b)
b is median if (a <= b <= c) or (c <= b <= a)
else c is median

ALWAYS use inclusive comparisons for "between" checks involving possible duplicate values
```

### Key Idea

> **"Between" checks that need to handle tied/duplicate values must use inclusive comparisons — a strict "between" check silently breaks the moment two of the compared values are equal, since neither strict inequality can hold in that case, and the classic symptom is a fallback branch firing when it shouldn't.**
