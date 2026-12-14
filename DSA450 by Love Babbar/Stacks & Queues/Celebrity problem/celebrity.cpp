class Solution {
    public:
      int celebrity(vector<vector<int>>& mat) {
          int n = mat.size();
          stack<int> st;
          
          //put all elements in stack, and discard the ones that know others
          for(int i=0; i < n; i++) {
              st.push(i);
          }
          
          while(st.size() > 1) {
              int a = st.top(); st.pop();
              int b = st.top(); st.pop();
              
              //a knows b, cannot be celebrity, remove this candidate
              if(mat[a][b] == 1)
                  st.push(b);
                  
              //b knows a, cannot be celebrity, remove this candidate
              else
                  st.push(a);
          }
          
          int candidate = st.top();
          
          //all rows must be 0, except diagonal
          for(int i=0; i < n; i++) 
              if(i != candidate && mat[candidate][i] != 0)
                  return -1;
                  
          //all cols except diagonal must be 1
          for(int j=0; j < n; j++) {
              if(j != candidate && mat[j][candidate] != 1)
                  return -1;
          }
          
          return candidate;
      }
  };