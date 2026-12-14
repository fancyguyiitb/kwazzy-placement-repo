class Solution {
    public:
      void sortStack(stack<int> &st) {
          if(st.empty())
              return;
        //pop the top element and sort the remaining stack
          int top = st.top(); st.pop();
          
          sortStack(st);
          //insert the popped element into correct sorted position in the stack
          sortedInsert(st, top);
      }
      
      void sortedInsert(stack<int> &st, int x) {
          //if stack is empty, or top is smaller than num, we insert the element
          if(st.empty() || x > st.top()) {
            st.push(x);
            return;
          }
          
          int top = st.top(); st.pop();
          
          sortedInsert(st, x);
          
          st.push(top);
      }
  };
  