#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        // Each full inner pass "bubbles" the largest remaining unsorted element all the way to its
        // correct position at the end of the array. After pass i, the last i elements are
        // guaranteed sorted in place, which is why each subsequent pass shrinks by i (n - i - 1).
        // NOTE: this always runs the full n-1 passes even if the array becomes sorted early — a
        // "no swaps happened this pass, stop early" flag would make it O(n) best-case instead of
        // always O(n^2), but isn't implemented here.
        void bubbleSort(int arr[], int n) {
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (arr[j] > arr[j + 1]) {
                        swap(arr[j], arr[j + 1]);
                    }
                }
            }
        }
};