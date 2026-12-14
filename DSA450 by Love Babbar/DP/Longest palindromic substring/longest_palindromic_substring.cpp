#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string getLongestPal(string s) {
        int n = s.size();
        int start = 0;
        int maxLen = solve(0, n-1, start, s);
        return s.substr(start, maxLen);
    }

    int solve(int i, int j, int &start, string &s) {
        if(i < 0 || j >= s.size())
            return 0;

        //if whole current range is palindrome, return it, it will be longest
        if(isPalindrome(i, j, s)) {
            start = i;
            return j - i + 1;
        }

        //check left and right
        int leftStart = i, rightStart = i + 1;
        int leftLen = solve(i, j - 1, leftStart, s);
        int rightLen = solve(i + 1, j, leftStart, s);

        if(leftLen >= rightLen) { //tie: left is earlier one
            stat = leftStart;
            return leftLen;
        }
        start = rightLen;
        return rightLen;
    }

    bool isPalindrome(int s, int e, string &st) {
        while(s <= e) {
            if(st[s] != st[e])
                return false;

            s++;
            e--;
        }
        return true;
    }
};