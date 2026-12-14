class Solution {
    public:
      int kthSmallest(vector<int> &arr, int k) {
          // code here
          priority_queue<int> pq;
          
          for(int el : arr) {
              pq.push(el);
              
              while(pq.size() > k)
                  pq.pop();
          }
          
          return pq.top();
      }
  };