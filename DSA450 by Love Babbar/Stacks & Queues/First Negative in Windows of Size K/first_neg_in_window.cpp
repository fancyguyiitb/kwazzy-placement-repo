class Solution {
  public:
    vector<int> firstNegInt(vector<int>& arr, int k) {
        //use a queue to store the negative integers in the current window of size k
        queue<int> q;
        vector<int> ans;

        //traverse through the array and add the negative integers to the queue
        for(int i=0; i < arr.size(); i++) {
            //add element to the queue if it is negative
            if(arr[i] < 0)
                q.push(i);

            //if the window size is reached, add the first negative integer to the answer vector
            if(i >= k-1) {
                //first remove the elements which are out of the current window
                if(!q.empty() && q.front() <= i-k)
                    q.pop();

                //if queue not empty, front 
                if(!q.empty())
                    ans.push_back(arr[q.front()]);
                //else there is no negative integer in the current window, so add 0 to the answer vector
                else
                    ans.push_back(0);
            }
        }
        return ans;
    }
};