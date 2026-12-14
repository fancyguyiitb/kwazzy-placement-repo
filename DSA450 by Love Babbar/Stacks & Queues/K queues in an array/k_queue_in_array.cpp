class kQueues {
    int n, k, freeSpot;
    int *arr, *front, *rear, *next;

public:
    kQueues(int n, int k) {
        this->n = n;
        this->k = k;

        // Array to store actual values
        arr = new int[n];

        // Stores the next index for each position
        // Used for both queue links and free-slot links
        next = new int[n];

        // Front and rear index for each queue
        front = new int[k];
        rear = new int[k];

        // Initially, all positions in arr are free
        freeSpot = 0;

        // Create a linked list of all free positions:
        // 0 -> 1 -> 2 -> ... -> n-1 -> -1
        for(int i = 0; i < n - 1; i++)
            next[i] = i + 1;

        next[n - 1] = -1;

        // Initially, all queues are empty
        for(int i = 0; i < k; i++) {
            front[i] = -1;
            rear[i] = -1;
        }
    }

    void enqueue(int x, int i) {
        // If there is no free position, array is full
        if(freeSpot == -1)
            return;

        // Get the first available position
        int index = freeSpot;

        // Move freeSpot to the next available position
        freeSpot = next[index];

        // Store the actual value
        arr[index] = x;

        // If queue i is empty
        if(front[i] == -1) {
            // First element is both front and rear
            front[i] = index;
            rear[i] = index;
        }
        else {
            // Link the old rear to the new element
            next[rear[i]] = index;

            // New element becomes the rear
            rear[i] = index;
        }

        // New rear has no next element
        next[index] = -1;
    }

    int dequeue(int i) {
        // If queue i is empty
        if(isEmpty(i))
            return -1;

        // Get index of the front element
        int index = front[i];

        // Move front to the next element
        front[i] = next[index];

        // If queue became empty, reset rear as well
        if(front[i] == -1)
            rear[i] = -1;

        // Return this index to the free-space linked list
        next[index] = freeSpot;
        freeSpot = index;

        // Return the actual value
        return arr[index];
    }

    bool isEmpty(int i) {
        return front[i] == -1;
    }

    bool isFull() {
        return freeSpot == -1;
    }
};