class Solution {
    public:
      vector<int> maxOfSubarrays(vector<int>& arr, int k) {
          //use a deque for storing the window elements
          deque<int> dq;
          vector<int> ans;
          //process the first window
          for(int i=0; i < k; i++) {
            //remove those elements that are not valid, i.e. all those elements on the back who are smaller than curr element
            while(!dq.empty() && arr[dq.back()] <= arr[i])
                dq.pop_back();

            //push curr element (index) into the dq
            dq.push_back(i);
          }

          //add answer for the first window
          ans.push_back(arr[dq.front()]);

          //process rest of the windows
          for(int i=k; i < arr.size(); i++) {
            //remove elements that are outisde ucrrent window scope
            while(!dq.empty() && dq.front() <= i - k)
                dq.pop_front();

            //remove those elements that are not valid, i.e. all those elements on the back who are smaller than curr element
            while(!dq.empty() && arr[dq.back()] <= arr[i])
                dq.pop_back();

            //push curr element (index) into the dq
            dq.push_back(i);

            ans.push_back(arr[dq.front()]);
          }

          return ans;
      }
  };