class Solution {
    public:
      int getMaxArea(vector<int> &arr) {
          int n = arr.size();
          //find nge and pse for all elements, store indexes, as we need width that we calculate using indexes
          vector<int> next = nse(arr);
          vector<int> prev = pse(arr);
          
          int maxArea = INT_MIN;
          
          for(int i=0; i < n; i++) {
              int l = arr[i];
              
              //if next is -1, convert is to n
              if(next[i] == -1)
                  next[i] = n;
              int b = next[i] - prev[i] - 1;
              
              int area = l * b;
              maxArea = max(area, maxArea);
          }
          
          return maxArea;
      }
      
      vector<int> nse(vector<int> &arr) {
          int n = arr.size();
          vector<int> ans(n, -1);
          stack<int> st;
          st.push(-1);
          
          for(int i = n-1; i >= 0; i--) {
              while(!st.empty() && arr[st.top()] >= arr[i])
                  st.pop();
                  
              if(!st.empty())
                  ans[i] = st.top();
                  
              st.push(i);
          }
          
          return ans;
      }
      
      vector<int> pse(vector<int> &arr) {
          int n = arr.size();
          vector<int> ans(n, -1);
          stack<int> st;
          st.push(-1);
          
          for(int i = 0; i < n; i++) {
              while(!st.empty() && arr[st.top()] >= arr[i])
                  st.pop();
                  
              if(!st.empty())
                  ans[i] = st.top();
                  
              st.push(i);
          }
          
          return ans;
      }
  };
  