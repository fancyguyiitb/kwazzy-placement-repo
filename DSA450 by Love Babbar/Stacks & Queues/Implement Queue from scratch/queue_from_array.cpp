class myQueue {
    int *arr;
    int size;
    int front;
    int rear;
  public:
    myQueue(int n) {
        // Define Data Structures
        arr = new int[n];
        size = n;
        front = 0;
        rear = 0;
    }

    bool isEmpty() {
        // check if the queue is empty
        return front == rear;
    }

    bool isFull() {
        // check if the queue is full
        return rear == size;
    }

    void enqueue(int x) {
        // Adds an element x at the rear of the queue.
        if(isFull())
            return;
        arr[rear++] = x;
    }

    void dequeue() {
        // Removes the front element of the queue.
        if(isEmpty())
            return;

        arr[front++] = -1; // Optional: Mark the dequeued position as -1
        if(front == rear) {
            //reset the queue when all elements are dequeued
            front = 0;
            rear = 0;
        }
    }

    int getFront() {
        // Returns the front element of the queue.
        if(isEmpty())
            return -1;
        return arr[front];
    }

    int getRear() {
        // Return the last element of queue
        if(isEmpty())
            return -1;
        //because rear always points to the next empty position
        return arr[rear - 1]; 
    }
};