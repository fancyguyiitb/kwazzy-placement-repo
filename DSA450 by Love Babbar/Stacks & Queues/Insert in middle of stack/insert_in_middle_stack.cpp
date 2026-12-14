class Solution {
    public:
        void insertAtMiddleHelper(stack<int>& s, int x, int count, int size) {
            // Base case: If we have reached the middle of the stack
            if (count == size / 2) {
                s.push(x); // Insert the new element at the middle
                return;
            }

            // Store the top element and pop it from the stack
            int topElement = s.top();
            s.pop();

            // Recursive call to reach the middle
            insertAtMiddleHelper(s, x, count + 1, size);

            // Push the stored top element back onto the stack
            s.push(topElement);
        }

        void insertAtMiddle(stack<int>& s, int x) {
            int size = s.size(); // Get the current size of the stack
            insertAtMiddleHelper(s, x, 0, size); // Start the recursive insertion
        }
};