#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // stable_sort (not plain sort) is required here: when two numbers have the same set-bit count,
    // their relative order from the original array must be preserved — a plain sort makes no such
    // guarantee for equal-comparing elements, while stable_sort explicitly does.
    vector<int> sortBySetBitCount(vector<int>& arr) {

        stable_sort(arr.begin(), arr.end(), [](int a, int b) {
            return __builtin_popcount(a) > __builtin_popcount(b); // descending by number of set bits
        });

        return arr;
    }
};