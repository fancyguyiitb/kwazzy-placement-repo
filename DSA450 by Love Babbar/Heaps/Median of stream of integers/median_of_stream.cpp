class Solution {
    public:
      vector<double> getMedian(vector<int> &arr) {
          vector<double> ans;

          //create a max heap for the smaller half and a min heap for the larger half
          priority_queue<int> maxHeap;
          priority_queue<int, vector<int>, greater<int>> minHeap;

          double median = 0;

          for(int i = 0; i < arr.size(); i++) {
            int num = arr[i];
            getMedian(num, maxHeap, minHeap, median);
            ans.push_back(median);
          }

          return ans;
      }

      void getMedian(int num, priority_queue<int>& maxHeap, priority_queue<int, vector<int>, greater<int>>& minHeap, double& median) {
        int solveCase = getCase(maxHeap, minHeap);
        switch(solveCase) {

            //size of max heap is equal to size of min heap
            case 0:
                //if number is greater than median, push it to the min heap
                if(num > median) {
                    minHeap.push(num);
                    //median will be top of min heap
                    median = minHeap.top();
                }
                else {
                    //if number is smaller than median, push it to the max heap
                    maxHeap.push(num);
                    //median will be top of max heap
                    median = maxHeap.top();
                }
                break;

            //size of max heap is greater than size of min heap
            case 1:
                //if number is greater than median, we push into the min heap
                if(num > median) {
                    minHeap.push(num);
                }
                else {
                    //we pop from max heap and push to min heap
                    minHeap.push(maxHeap.top());
                    maxHeap.pop();
                    maxHeap.push(num);
                }
                //median will be average of top of max heap and top of min heap
                median = (maxHeap.top() + minHeap.top()) / 2.0;
                break;
            
            //size of min heap is greater than size of max heap
            case 2:
                //if number is smaller than median, we push into the max heap
                if(num < median) {
                    maxHeap.push(num);
                }
                else {
                    //we pop from min heap and push to max heap
                    maxHeap.push(minHeap.top());
                    minHeap.pop();
                    minHeap.push(num);
                }
                //median will be average of top of max heap and top of min heap
                median = (maxHeap.top() + minHeap.top()) / 2.0;
                break;
        }
      }

      int getCase(priority_queue<int>& maxHeap, priority_queue<int, vector<int>, greater<int>>& minHeap) {
        if(maxHeap.size() == minHeap.size())
          return 0;
        else if(maxHeap.size() > minHeap.size())
          return 1;
        else
          return 2;
      }
  };
  