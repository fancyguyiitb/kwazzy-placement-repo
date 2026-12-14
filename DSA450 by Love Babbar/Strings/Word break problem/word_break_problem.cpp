#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    bool wordBreak(string &s, vector<string> &dictionary) {
        return solveRec(0, s, dictionary);
    }

    bool solveRec(int idx, string &s, vector<string> &dictionary) {
        if(idx >= s.size())
            return true;

        for(int i=idx; i < s.size(); i++) {
            string curr = s.substr(idx, i - idx + 1);

            if(findInDictionary(curr, dictionary)) {
                if(solveRec(i + 1, s, dictionary))
                    return true;
            }
        }
        return false;
    }

    bool findInDictionary(string &s, vector<string> &dictionary) {
        for(auto word : dictionary) {
            if(s == word)
                return true;
        }
        return false;
    }
};