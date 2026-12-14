#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // Stack-based matching: an opening bracket is remembered until its closer shows up. A closer
    // is only valid if it matches whatever opener is currently "most recently still open" (the top
    // of the stack) — that's exactly what makes nesting order matter, e.g. "([)]" is rejected even
    // though every bracket type individually has a matching partner somewhere in the string.
    bool isBalanced(string& s) {
        stack<char> st;

        for(char ch : s) {
            //if opening bracket, push to stack
            if(ch == '(' || ch == '{' || ch == '[') {
                st.push(ch);
            }

            else {
                //check if stack is empty or not, if empty return false
                //(a closing bracket with nothing open to match it can never be valid)
                if(st.empty()) {
                    return false;
                }

                //check if closing bracket matches the top of stack, if not return false
                char top = st.top();
                if((ch ==')' && top == '(') || (ch == '}' && top == '{') || (ch == ']' && top == '[')) {
                    st.pop();
                }
                else {
                    return false;
                }
            }
        }
        // after processing every character, any brackets still on the stack were opened but never
        // closed — the string is only balanced if none remain
        return st.empty();
    }
};