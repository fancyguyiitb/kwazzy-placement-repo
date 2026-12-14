#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int kthMax(vector<int> &arr, int k) {
        sort(arr.begin(), arr.end(), greater<int>()); // Sort in descending order
        return arr[k - 1]; // Return the k-th maximum element
    }
    int kthMin(vector<int> &arr, int k) {
        sort(arr.begin(), arr.end()); // Sort in ascending order
        return arr[k - 1]; // Return the k-th minimum element
    }
    int kthMaxOptimized(vector<int> &arr, int k) {
        // NOTE: building a heap from all n elements is itself O(n), and popping k-1 times is
        // O(k log n) — so this is only meaningfully "optimized" over a full sort when k is small
        // relative to n. A true k-sized min-heap (keep only the k largest seen so far) would avoid
        // the O(n) heap-build cost and use O(k) space instead of O(n).
        priority_queue<int> maxHeap(arr.begin(), arr.end()); // Create a max heap, and initialize it with the elements of the array
        for (int i = 1; i < k; ++i) {
            maxHeap.pop(); // Remove the top k-1 elements
        }
        return maxHeap.top(); // Return the k-th maximum element
    }
    int kthMinOptimized(vector<int> &arr, int k) {
        // same trade-off as kthMaxOptimized above, mirrored for the minimum end
        priority_queue<int, vector<int>, greater<int>> minHeap(arr.begin(), arr.end()); // Create a min heap
        for (int i = 1; i < k; ++i) {
            minHeap.pop(); // Remove the top k-1 elements
        }
        return minHeap.top(); // Return the k-th minimum element
    }
};