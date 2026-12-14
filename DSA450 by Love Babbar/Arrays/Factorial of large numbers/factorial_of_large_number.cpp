#include <bits/stdc++.h>
using namespace std;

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