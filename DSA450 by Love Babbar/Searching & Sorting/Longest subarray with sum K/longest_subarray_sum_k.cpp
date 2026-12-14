class Solution {
public:
    // Prefix sum + hash map of FIRST occurrences: a subarray (l, i] sums to k exactly when
    // prefix[i] - prefix[l] == k, i.e. prefix[l] == prefix[i] - k. Storing only the first index a
    // given prefix sum was seen at (not every occurrence) is what maximizes the resulting subarray
    // length — the earliest matching l gives the longest possible span to i.
    int longestSubarray(vector<int>& arr, int k) {

        unordered_map<long long, int> firstIndex;

        long long prefix = 0;
        int maxLength = 0;

        for(int i = 0; i < arr.size(); i++) {

            prefix += arr[i];

            // Subarray from 0 to i (i.e. l = -1, "before the array starts" — not representable as
            // a stored firstIndex entry, so handled as a special case here)
            if(prefix == k)
                maxLength = max(maxLength, i + 1);

            // Need previous prefix = prefix - k
            int remaining = prefix - k;
            if(firstIndex.find(remaining) != firstIndex.end()) {
                maxLength = max(
                    maxLength,
                    i - firstIndex[remaining]
                );
            }

            // Store ONLY the first occurrence
            if(firstIndex.find(prefix) == firstIndex.end()) {
                firstIndex[prefix] = i;
            }
        }

        return maxLength;
    }
};