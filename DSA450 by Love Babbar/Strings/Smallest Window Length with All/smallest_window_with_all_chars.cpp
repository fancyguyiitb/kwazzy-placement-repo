#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int findSubString(string& s) {
        //find all distinct characters in the string
        set<char> distinct(s.begin(), s.end());
        int required = distinct.size();
        int formed = 0, left = 0, maxLen = INT_MIN;

        unordered_map<char, int> freq;

        for(int right = 0; right < s.size(); right++) {
            freq[s[right]]++;

            //if this is the first time we have seen this character, increment formed
            if(freq[s[right]] == 1) {
                formed++;
            }

            //valid window found, try to shrink it from the left
            while(formed == required) {
                maxLen = min(maxLen, right - left + 1);

                //remove the leftmost character from the window
                mp[s[left]]--;

                //if this character is no longer in the window, decrement formed
                if(mp[s[left]] == 0) {
                    formed--;
                }

                //move the left pointer to the right to shrink the window
                left++;
            }
        }

        return maxLen = INT_MIN ? 0 : maxLen; //if no valid window found, return 0
    }
};