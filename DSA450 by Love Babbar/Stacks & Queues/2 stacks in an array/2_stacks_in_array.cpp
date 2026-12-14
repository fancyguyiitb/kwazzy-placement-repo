class twoStacks {
    int *arr;
    int size;
    int top1, top2;

  public:
    twoStacks() {
        // Initialize the top pointers of both stacks
        //given the constraints, the max stack size is 100
        size = 100;
        arr = new int[size];
        top1 = -1;
        top2 = size;
    }

    void push1(int x) {
        // Insert the given element at the top of the first stack
        
        //MUST be atleast 1 space available to insert, so we check if the difference between top2 and top1 is greater than 1
       if(top2 - top1 > 1) {
            ++top1;
            arr[top1] = x;
        }
        else
            return;
        
    }

    void push2(int x) {
        // Insert the given element at the top of the second stack
        
        //must be atleast 1 space available
        if(top2 - top1 > 1) {
            --top2;
            arr[top2] = x;
        }
        else
            return;
        
    }

    int pop1() {
        // Remove and return the top element of the first stack
        // Return -1 if the stack is empty
        if(top1 >= 0) {
            int el = arr[top1];
            top1--;
            return el;
        }
        
        return -1;
    }

    int pop2() {
        // Remove and return the top element of the second stack
        // Return -1 if the stack is empty
        
        if(top2 < size) {
            int el = arr[top2];
            top2++;
            return el;
        }
        
        return -1;
        
    }
};