class Solution {
    public:
        vector<string> removeInvalidParentheses(string s) {
            int minRemoved = INT_MAX;
            unordered_set<string> ans;
            string curr;
    
            solve(s, 0, curr, 0, minRemoved, ans);
            
            return vector<string>(ans.begin(), ans.end());
        }
    
        void solve(string &s,
               int idx,
               string &curr,
               int removed,
               int &minRemoved,
               unordered_set<string> &ans) {
        
        // base case
        if(idx == s.size()) {
            if(isValid(curr)) {
                if(removed < minRemoved) {
                    //update minRemoved and clear the answer, then add the newest string
                    minRemoved = removed;
                    ans.clear();
                    ans.insert(curr);
                }
                else if(removed == minRemoved)
                    ans.insert(curr);
            }
            return;
        }
        
        // choice 1: keep s[idx]
        curr.push_back(s[idx]);
        solve(s, idx + 1, curr, removed, minRemoved, ans);
        curr.pop_back();
        
        // choice 2: remove s[idx] (if it's a parenthesis), update the removed count
        if(s[idx] == '(' || s[idx] == ')')
            solve(s, idx + 1, curr, removed + 1, minRemoved, ans);
        }
    
        bool isValid(string &s) {
            stack<int> st;
            for(char ch : s) {
                if(ch == '(')
                    st.push(ch);
    
                else if(ch == ')') {
                    if(st.empty())
                        return false;
    
                    st.pop();
                }
            }
    
            return st.empty();
        }
    };