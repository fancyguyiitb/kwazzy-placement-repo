class Solution {
    public:
        vector<int> mergeHeaps(vector<int>& a, vector<int>& b) {
            //brute: use a maxheap data structure to merge the two heaps
            //optimal: merge the two arrays and then build a maxheap from the merged array
            int n = a.size();
            int m = b.size();
            vector<int> merged(n + m);
            for(int i = 0; i < n; i++) {
                merged[i] = a[i];
            }
            for(int i = 0; i < m; i++) {
                merged[n + i] = b[i];
            }
            buildHeap(merged);
            return merged;
        }

        void buildHeap(vector<int>& arr) {
            //since leaf nodes are already heaps, we start with the last non-leaf node and go up
            for(int i = n/2 - 1; i >= 0; i--) {
                heapify(arr, n, i);
            }
        }

        void heapify(vector<int>& arr, int n, int i) {
            int largest = i;
            int left = 2*i + 1;
            int right = 2*i + 2;

            if(left < n && arr[left] > arr[largest])
                largest = left;
            if(right < n && arr[right] > arr[largest])
                largest = right;

            if(largest != i) {
                swap(arr[i], arr[largest]);
                heapify(arr, n, largest);
            }
        }
};