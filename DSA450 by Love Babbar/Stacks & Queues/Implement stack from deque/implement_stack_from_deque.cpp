class myStack {
    deque<int> dq;

  public:

    void push(int x) {
        // Inserts an element x at the top of the stack
        dq.push_back(x);
    }

    void pop() {
        // Removes an element from the top of the stack
        if(dq.empty())
            return;
        dq.pop_back();
    }

    int top() {
        // Returns the top element of the stack
        // If stack is empty, return -1
        if(dq.empty())
            return -1;
        return dq.back();
    }

    int size() {
        // Returns the current size of the stack
        return dq.size();
    }
};
