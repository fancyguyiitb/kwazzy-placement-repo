#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int countMinReversals(string s) {
        //odd length string cannot be balanced
        if(s.length() % 2 != 0)
            return -1;

        //remove all balanced pairs from the string, and count the remaining unbalanced brackets
        // (e.g. "{{}" reduces to just "{" once its "{}" pair cancels out)

        stack<int> st;
        for(char ch : s) {
            if(ch == '{')
                st.push(ch);

            else {
                // a '}' cancels out with an OPENING '{' on top of the stack (that's what makes a
                // matched pair) — checking st.top() == '}' here was the bug: comparing a closer
                // against another closer can never represent a valid match, so it either always
                // failed to cancel real pairs or (worse) silently never fired the intended check,
                // leaving far too many brackets on the stack (confirmed via brute-force comparison:
                // e.g. the buggy version returned 0 for "}}}}", which is clearly not balanced)
                if(!st.empty() && st.top() == '{')
                    st.pop();

                else
                    st.push(ch);
            }
        }

        // after removing every matched pair, whatever's left on the stack is guaranteed to look
        // like a run of unmatched '}' followed by a run of unmatched '{' (all closers necessarily
        // precede all openers in what remains, since anything else would have been cancellable)
        int open = 0, close = 0;
        while(!st.empty()) {
            if(st.top() == '{')
                open++;
            else
                close++;

            st.pop();
        }

        // each reversal can fix TWO leftover brackets of the same kind at once: flipping one '{'
        // among a leftover run of '{'s into a '}' pairs it with an adjacent leftover '{' (now a
        // valid "{}"), so ceil(open/2) reversals clear all the leftover '{'s, and symmetrically for
        // the leftover '}'s — an odd leftover of one kind needs one extra reversal to pair up
        return (open + 1) / 2 + (close + 1) / 2;
    }
};