class Solution {
  public:
    int cntSubarrays(vector<int> &arr, int k) {
        //we will use the prefix sum and hash map to store the frequency of prefix sum
        unordered_map<int, int> mp;
        mp[0] = 1; //to handle the case when prefix sum itself is equal to k
        int prefixSum = 0, count = 0;

        for(int i=0; i < arr.size(); i++) {
            prefixSum += arr[i];

            // if some earlier prefix sum equals (prefixSum - k), the subarray between that earlier
            // point and here sums to exactly k
            int remainingSum = prefixSum - k;

            // count subarrays ending at i using prefix sums seen so far (indices < i), BEFORE
            // recording the current prefixSum itself — this is what correctly excludes counting an
            // empty subarray, while mp[0]=1 (seeded before the loop) still lets a subarray starting
            // at index 0 be counted when prefixSum itself equals k
            count += mp[remainingSum];

            mp[prefixSum]++;
        }

        return count;
    }
};