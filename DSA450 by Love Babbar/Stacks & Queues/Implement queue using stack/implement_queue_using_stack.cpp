#include <stack>
class myQueue {
    stack<int> s;
  public:
    myQueue() {
        // Initialize your data members
    }

    void enqueue(int x) {
        // take all elements from s and push them to a temporary stack
        stack<int> temp;
        while(!s.empty()) {
            temp.push(s.top());
            s.pop();
        }
        // push the new element to s
        s.push(x);
        // push all elements back from temp to s
        while(!temp.empty()) {
            s.push(temp.top());
            temp.pop();
        }
    }

    void dequeue() {
        // Implement dequeue operation
        if(s.empty())
            return;
        //top of the stack is the front of the queue, so pop it
        s.pop();
    }

    int front() {
        // Implement front operation
        if(s.empty())
            return -1;
        return s.top(); //top of the stack is the front of the queue
    }

    int size() {
        // Implement size operation
        return s.size();
    }
};
