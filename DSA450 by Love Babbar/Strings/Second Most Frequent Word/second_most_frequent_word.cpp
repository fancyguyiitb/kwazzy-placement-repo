class Solution {
  public:
    // NOTE: despite the "Second Most Frequent Word" problem name, this returns the FREQUENCY
    // (occurrence count) of the second most frequent distinct word, not the word itself.
    int secFrequent(vector<string> &arr) {
        //base case
        if(arr.size() == 0 || arr.size() == 1)
            return -1;

        unordered_map<string, int> mp;
        for(string s : arr)
            mp[s]++;

        int first = INT_MIN, second = INT_MIN;

        // Standard single-pass "track top 2 distinct values" pattern. Order-independent: even if a
        // smaller frequency is mistakenly assigned to `second` before the true largest frequency is
        // seen, the `freq > first` branch correctly demotes the old `first` down into `second` once
        // that larger value does arrive, so the final result doesn't depend on iteration order.
        for(auto it : mp) {
            int freq = it.second;

            if(freq > first) {
                second = first;
                first = freq;
            }

            // only update `second` here if this freq wasn't just consumed by the branch above
            // (i.e. it's a genuinely different, smaller-than-first value) and it beats the current second
            if(freq < first && freq > second)
                second = freq;
        }

        // second stays INT_MIN only if every word shares the exact same frequency (no second
        // distinct frequency value exists at all), or the map somehow has fewer than 2 entries
        if(second == INT_MIN)
            return -1;

        return second;
    }
};