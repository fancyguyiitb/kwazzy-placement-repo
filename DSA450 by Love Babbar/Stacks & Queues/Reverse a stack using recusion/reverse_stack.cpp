class Solution {
    public:
      void reverseStack(stack<int> &st) {
          // code here
          //take top, reverse the rest of the stack, insert at bottom
          if(st.empty())
              return;
              
          int top = st.top();
          st.pop();
          //reverse the rest of the stack
          reverseStack(st);
          //now insert the top element at the bottom of the stack
          insertAtBottom(st, top);
      }
      
      void insertAtBottom(stack<int> &st, int x) {
          if(st.empty()) {
              st.push(x);
              return;
          }
  
          int top = st.top();
          st.pop();
  
          insertAtBottom(st, x);
  
          st.push(top);
      }
  };