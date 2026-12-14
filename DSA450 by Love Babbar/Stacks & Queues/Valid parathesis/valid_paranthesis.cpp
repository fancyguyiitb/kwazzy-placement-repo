class Solution {
    public:
      bool isBalanced(string& s) {
          // code here
          stack<char> st;
          
          for(char ch : s) {
            //if we encounter an opening bracket, we push it onto the stack
              if(ch == '(' || ch == '{' || ch == '[')
                  st.push(ch);
            //else we check if stack is empty or not
              else {
                  //if the stack is empty, it means we have encountered a closing bracket without a matching opening bracket, so we return false
                  if(st.empty())
                      return false;
                      
                  char top  = st.top();
                  
                  //now we match the top of the stack with the current closing bracket. If they match, we pop the top of the stack. If they don't match, we return false.
                  if((top == '(' && ch == ')') || (top == '{' && ch == '}') || (top == '[' && ch == ']'))
                      st.pop();
                      
                  else
                    return false;
              }
          }
          
          return st.empty(); //if the stack is empty, it means all opening brackets have been matched with closing brackets, so we return true. Otherwise, we return false.
      }
  };