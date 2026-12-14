class Solution {
    public:
        void convertMinToMax(vector<int>& arr) {
            //since leaf nodes are already heaps, we start with the last non-leaf node and go up
            for(int i = arr.size()/2 - 1; i >= 0; i--) {
                heapify(arr, arr.size(), i);
            }
        }

        void heapify(vector<int>& arr, int n, int i) {
            int largest = i;
            int left = 2*i + 1;
            int right = 2*i + 2;

            if(left < size && arr[left] > arr[largest])
                largest = left;
            if(right < size && arr[right] > arr[largest])
                largest = right;
            if(largest != i) {
                swap(arr[i], arr[largest]);
                heapify(arr, n, largest);
            }
        }
};