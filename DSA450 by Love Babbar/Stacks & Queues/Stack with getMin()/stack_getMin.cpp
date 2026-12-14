class SpecialStack {
    //main trick is to store the minimum value along with the element in the stack, so that we can get the minimum value in O(1) time complexity.
    stack<pair<int, int>> st;
  public:
    SpecialStack() {
        // Define Stack
    }

    void push(int x) {
        // Add an element to the top of Stack
        pushHelper(st, x);
    }
    
    void pushHelper(stack<pair<int, int>> &st, int x) {
        //if stack is empty, push the element and set min as the element itself, 
        //else, the minimum value will be the minimum of x and the current minimum value (which is stored in the second element of the top pair)
        int minVal = st.empty() ? x : min(x, st.top().second);
        st.push({x, minVal});
    }

    void pop() {
        // Remove the top element from the Stack, also update min
        if(st.empty())
            return;
            
        st.pop();
    }

    int peek() {
        // Returns top element of the Stack
        if(st.empty())
            return -1;
        return st.top().first;
    }

    bool isEmpty() {
        // Check if stack is empty
        return st.empty();
    }

    int getMin() {
        // Finds minimum element of Stack
        if(st.empty())
            return -1;
        return st.top().second;
    }
};