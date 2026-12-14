# Factorial of Large Numbers

## Problem

Given an integer `n`, compute `n!` (factorial) exactly, even when the result is far too large to fit in any built-in integer type. Return the digits of the result as a `vector<int>`, most significant digit first.

Examples:

```text
n = 5  → [1, 2, 0]              (5! = 120)
n = 10 → [3, 6, 2, 8, 8, 0, 0]  (10! = 3628800)
```

---

## Intuition

A 64-bit (or even 128-bit) integer overflows well before `n` gets very large (`20!` already exceeds a 64-bit signed range). The standard fix is **arbitrary-precision arithmetic**: represent the number as an array of individual decimal digits, and implement multiplication the same way it's done by hand — multiply each digit by the small multiplier, carry the overflow into the next digit, repeat.

`temp` stores the digits **little-endian** (`temp[0]` = ones digit, `temp[1]` = tens digit, etc.) since that's the natural direction carries propagate during multiplication. The final result is reversed into `ans` (most significant digit first) only at the very end, for a human-readable output.

---

## Approach

**`factorial(n)`:**

1. `temp` starts representing the number `1` (`temp[0] = 1`, `size = 1`).
2. For each `mul` from `2` to `n`, multiply the running big number by `mul` (this is exactly `1 * 2 * 3 * ... * n`).
3. Reverse `temp[0..size-1]` into `ans` (most significant digit first) and return it.

**`multiply(temp, size, mul)`:** grade-school long multiplication of the big number by the small int `mul`:

1. `carry = 0`.
2. For each existing digit `temp[i]`: compute `product = temp[i] * mul + carry`. The new digit is `product % 10`, and the new `carry` is `product / 10` (the part that overflows into the next digit).
3. After processing every existing digit, if there's still a nonzero `carry`, it means the result has grown new higher-order digits — flush the carry into `temp[size]`, `temp[size+1]`, etc., extending `size` as needed (passed by reference, so the growth is visible to the caller).

---

## Code

```cpp
class Solution {
  public:
    vector<int> factorial(int n) {
        int size = 1;
        // NOTE: this MUST be a small bounded size, not INT_MAX — vector<int>(INT_MAX, 0) tries to
        // allocate ~2.1 billion ints (~8GB) and will crash with bad_alloc (or hang) immediately.
        // 10000 digits comfortably covers factorials well beyond any realistic input size (e.g.
        // 3000! has ~9130 digits; 1000! has ~2568).
        vector<int> temp(10000, 0);

        //first digit for multiplication needs to be 1
        temp[0] = 1;

        for(int mul = 2; mul <= n; mul++) {
            multiply(temp, size, mul);
        }

        vector<int> ans;
        for(int i = size - 1; i >= 0; i--) {
            ans.push_back(temp[i]);
        }

        return ans;
    }

    // Grade-school long multiplication of a big number (digits stored little-endian in `temp`,
    // temp[0] = least significant digit) by a small int `mul`. Same idea as multiplying by hand:
    // multiply each digit, carry the overflow into the next digit, then flush any leftover carry
    // into new higher-order digits at the end (growing `size` as needed).
    void multiply(vector<int> &temp, int &size, int mul) {
        int carry = 0;

        for(int i = 0; i < size; i++) {
            int product = temp[i] * mul + carry;
            temp[i] = product % 10;
            carry = product / 10;
        }

        while(carry) {
            temp[size] = carry % 10;
            carry /= 10;
            size++;
        }
    }
};
```

---

## Example

Consider `n = 5` (`5! = 120`):

```text
Start: temp=[1], size=1   (represents "1")

mul=2: i=0: product=1*2+0=2 -> temp[0]=2, carry=0          temp=[2], size=1   ("2")
mul=3: i=0: product=2*3+0=6 -> temp[0]=6, carry=0          temp=[6], size=1   ("6")
mul=4: i=0: product=6*4+0=24 -> temp[0]=4, carry=2
       flush carry: temp[1]=2%10=2, carry=0, size=2         temp=[4,2], size=2   ("24")
mul=5: i=0: product=4*5+0=20 -> temp[0]=0, carry=2
       i=1: product=2*5+2=12 -> temp[1]=2, carry=1
       flush carry: temp[2]=1%10=1, carry=0, size=3         temp=[0,2,1], size=3   ("120")

ans = reverse(temp[0..2]) = [1, 2, 0]
```

`factorial(5)` returns **`[1, 2, 0]`**, representing `120`.

---

## Complexity

- **Time:** `O(n · D)` where `D` is the number of digits in the result at each step (which grows roughly proportionally to `n log n` overall by Stirling's approximation) — each of the `n-1` multiplications touches every digit accumulated so far.
- **Space:** `O(D)` for the fixed-capacity `temp` buffer, where `D` is the (bounded) maximum digit count the buffer was sized for.

---

## Pattern to Remember

```text
temp[] holds digits little-endian, starts as "1"
for mul in [2, n]:
  carry = 0
  for each existing digit: product = digit*mul + carry; digit = product%10; carry = product/10
  flush any remaining carry into new higher digits (size grows)
reverse temp[0..size-1] for the final most-significant-digit-first answer
```

### Key Idea

> **Arbitrary-precision arithmetic is just manual long multiplication mechanized: store digits in an array, multiply-and-carry exactly like doing it by hand on paper, and let the "carry" step naturally grow the number of digits whenever the result overflows what's currently there.**
