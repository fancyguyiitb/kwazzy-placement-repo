class Solution {
    public:
      bool checkRedundancy(string &s) {
          stack<char> st;
          
          for(char ch : s) {
              //if opening bracket or operator, add it to the stack
              if(ch == '(' || ch == '+' || ch == '-' || ch == '/' || ch == '*')
                  st.push(ch);
                  
              //else if we get a closing bracket
              else if(ch ==')') {
                  bool redundant  = true;
                  while(!st.empty() && st.top() != '(') {
                      char top = st.top(); st.pop();
                      if(top == '+' || top == '-' || top == '/' || top == '*')
                          redundant = false;
                  }
                  
                  //remove the '('
                  if(!st.empty())
                      st.pop();
                      
                  if(redundant)
                      return true;
              }
          }
          //whole string processed, no redundant bracket found
          return false;
      }
  };
  