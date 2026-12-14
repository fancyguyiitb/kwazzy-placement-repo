class Solution {
    public:
      int minCost(vector<int>& arr) {
          //pick the smallest two, add and push pack to the heap
          if(arr.size() == 0 || arr.size() == 1)
              return 0;
              
          priority_queue<int, vector<int>, greater<int>> pq;
          
          for(int el : arr)
              pq.push(el);
          
          int totalCost = 0;
          while(pq.size() > 1) {
              int cost = 0;
              int a = pq.top(); pq.pop();
              int b = pq.top(); pq.pop();
              
              cost = a + b;
              totalCost += cost;
              pq.push(cost);
          }
          
          return totalCost;
          
      }
  };