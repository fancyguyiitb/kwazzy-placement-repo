#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int transform(string &s1, string &s2) {
        if(s1.length() != s2.length()) {
            return -1; //different lengths, impossible to transform
        }

        //we need to find longest suffix of s1 which is also a prefix of s2, because we can keep that part as it is and only need to change the rest
        int n = s1.length();
        //find the longest suffix of s1 which is also a prefix of s2
        int i = n - 1, j = n - 1;
        while(i >= 0 && j >= 0) {
            if(s1[i] == s2[j]) {
                i--;
                j--;
            } else {
                i--;
            }
        }

        //ans is the number of characters we need to change in s1 to make it equal to s2, which is the length of s1 minus the length of the longest suffix of s1 which is also a prefix of s2
        return n - (n - 1 - j); //n - (length of longest suffix of s1 which is also a prefix of s2)
    }
};
