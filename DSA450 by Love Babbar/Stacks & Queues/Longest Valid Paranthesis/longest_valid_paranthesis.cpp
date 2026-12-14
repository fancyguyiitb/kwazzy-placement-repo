class Solution {
    public:
      int maxLength(string& s) {
          //use stack to store indexes of open brackets
          stack<int> st;
          //edge case: when valid string starts from 0th index itself
          st.push(-1);
          
          int maxLen = INT_MIN;
          
          for(int i = 0; i < s.size(); i++) {
              if(s[i] == '(')
                  st.push(i);
                  
              else {
                  //pop one closing bracket to balance
                  st.pop();
                  if(st.empty()) {
                      //no matching '(', push this index as the new base index
                      st.push(i);
                  }
                  
                  else {
                      //current valid length = i - last unmatched index
                      maxLen = max(maxLen, i - st.top());
                  }
              }
          }
          
          return maxLen == INT_MIN ? 0 : maxLen;
      }
  };