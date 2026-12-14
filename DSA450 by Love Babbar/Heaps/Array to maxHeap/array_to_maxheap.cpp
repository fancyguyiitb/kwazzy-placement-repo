class Solution {
    public:
      void buildHeap(vector<int>& arr) {
          int n = arr.size();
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