class Node {
    public:
        int data;
        int row;
        int col;
        Node(int val, int r, int c) {
            data = val;
            row = r;
            col = c;
        }
};
class Compare {
    bool operator()(Node* a, Node* b) {
        return a->data > b->data;
    }
};
class Solution {
    public:
        pair<int, int> smallestRange(vector<vector<int>>& nums) {
            //create a min heap to store the nodes of the k sorted lists
            priority_queue<Node*, vector<Node*>, Compare>> pq;

            //push first element of each list to the heap
            for(int i = 0; i < nums.size(); i++) 
                pq.push(new Node(nums[i][0], i, 0));

            int mini = INT_MAX, maxi = INT_MIN, start = 0, end = 0;

            //process the heap until one of the lists is exhausted
            while(!pq.empty()) {
                auto top = pq.top(); pq.pop();

                //this is the current smallest element
                mini = top->data;

                //update the range if we find a new smaller range
                if(maxi - mini < end - start) {
                    start = mini;
                    end = maxi;
                }

                //if next element exists, push it to the heap
                if(top.col + 1 < nums[top.row].size()) {
                    pq.push(new Node(nums[top.row][top.col + 1], top.row, top.col + 1));
                    //update the maxi here
                    maxi = max(maxi, nums[top.row][top.col + 1]);
                }
                //else, one of the lists is exhausted so we can break out of the loop
                else
                    break;
            }

            return {start, end};
        }
}