#include <bits/stdc++.h>
class Solution {
  public:
    bool wordBreak(string &s, vector<string> &dictionary) {
        //split the string into parts and search within the dictionary
        // int n = s.size();
        // vector<int> dp(n, -1);
        return solveTab(s, dictionary);
    }

    bool solveTab(string &s, vector<string> &dictionary) {
        int n = s.size();
        vector<bool> dp(n + 1, false);
        //base case: reached end, return true
        dp[n] = true;

        for(int start = n - 1; start >= 0; start--) {

            for(int end = start; end < s.size(); end++) {
                string curr = s.substr(start, end - start + 1);

                if(find(curr, dictionary) && dp[end + 1]) {
                    dp[start] = true;
                    break;
                }
            }
        }

        return dp[0];
    }

    bool solveMem(int start, string &s, vector<string> &dictionary, vector<int> &dp) {
        if(start >= s.size())
            return true;

        if(dp[start] != -1)
            return dp[start];

        for(int end = start; end < s.size(); end++) {
            string curr = s.substr(start, end - start + 1);

            if(find(curr, dictionary))
                if(solveMem(end + 1, s, dictionary, dp))
                    return dp[start] = true;
        }

        return dp[start] = false;
    }

    bool solveRec(int start, string &s, vector<string> &dictionary) {
        //all chars matched, return true
        if(start >= s.size())
            return true;

        //search all substrings starting from this index in the dictionary
        for(int end = start; end < s.size(); end++) {
            //create the substring ending at 'end' and startng at 'start'
            string curr = s.substr(start, end - start + 1);

            //if present in dictionary, search for substrings starting at the next index of 'end', (end + 1)
            if(find(curr, dictionary))
                if(solveRec(end + 1, s, dictionary))
                    return true;
        }

        //else return false
        return false;
    }

    bool find(string &curr, vector<string> &dic) {
        for(string s : dic)
            if(s == curr)
                return true;

        return false;
    }
};