class Solution {
    public:
        int kthLargest(vector<int> &arr, int k) {
            // Min-heap of size k
            // Stores the k largest subarray sums seen so far
            priority_queue<int, vector<int>, greater<int>> pq;
    
            int n = arr.size();
    
            // Generate every subarray
            for(int i = 0; i < n; i++) {
                int sum = 0;
    
                for(int j = i; j < n; j++) {
                    sum += arr[j];
    
                    // Add first k sums
                    if(pq.size() < k) {
                        pq.push(sum);
                    }
                    else if(sum > pq.top()) {
                        // Replace the smallest among our k largest sums
                        pq.pop();
                        pq.push(sum);
                    }
                }
            }
    
            // Smallest among the k largest = kth largest
            return pq.top();
        }
    };