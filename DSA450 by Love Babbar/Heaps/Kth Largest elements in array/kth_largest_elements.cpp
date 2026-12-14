class Solution {
    public:
      vector<int> kLargest(vector<int>& arr, int k) {
          // brute: sort the array, return kth largest
          //optimal: use minheap
          
          priority_queue<int, vector<int>, greater<int>> pq;
          
          for(int el : arr) {
              pq.push(el);
              
              while(pq.size() > k)
                  pq.pop();
          }
          vector<int> ans;
          while(!pq.empty()) {
              ans.push_back(pq.top());
              pq.pop();
          }
          
          reverse(ans.begin(), ans.end());
          
          return ans;
      }
  };