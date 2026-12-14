class Solution {
    public:
      void deleteMid(stack<int>& s) {
          int size = s.size();
          // code here
          solve(s, 0, size);
      }
      
      void solve(stack<int> &s, int count, int size) {
          if(count == size / 2) {
              s.pop();
              return;
          }
          int top = s.top();
          s.pop();
          solve(s, count + 1, size);
          s.push(top);
      }
  };