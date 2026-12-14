class Solution {
  public:
    vector<string> generateIp(string &s) {
        vector<string> ans;
        solve(0, 0, "", s, ans);
        return ans;
    }
    
    // Backtracking: at each step, try every valid length (1, 2, or 3 digits) for the NEXT octet
    // starting at `index`, and recurse. `curr` accumulates the IP built so far, with a trailing '.'
    // after each octet (stripped off only once a complete 4-octet answer is confirmed).
    void solve(int index, int parts, string curr, string &s, vector<string> &ans) {
        //base case: entire string exhausted and exactly 4 aprts have been created
        if(index == s.size() && parts == 4) {
            //remove trailing '.'
            curr.pop_back();
            //append to answer and return
            ans.push_back(curr);
            return;
        }

        //also, if number of parts are greater than 4, path is invalid, so return
        // (in practice this only fires one level after parts already hit 4 with index < s.size(),
        // since that state falls through the base case above and tries one more octet before
        // finally getting pruned here — functionally harmless, just one avoidable extra call)
        if(parts > 4)
            return;

        //try all length parts: only 1,2,3 are valid lengths
        for(int len = 1; len <= 3; len++) {

            //if new lenth is invalid from current index
            if(index + len > s.size())
                break;

            //now check for all lengths
            string part = s.substr(index, len);

            if(isValid(part))
                solve(
                    //new length
                    index + len,
                    //increment parts by 1
                    parts + 1,
                    //update current string with part, and add '.'
                    curr + part + '.',
                    s,
                    ans
                    );
        }
    }
    
    // an octet is valid if: 1-3 digits long, no leading zero UNLESS the whole octet is exactly "0",
    // and its numeric value is in [0, 255]
    bool isValid(string part) {
        //length check
        if(part.size() > 3 || part.size() < 1)
            return false;

        //leading zeros check: only '0' is allowed
        if(part.size() > 1 && part[0] == '0')
            return false;
        
        //convert number represented by string into integer
        int num = stoi(part);
        
        return num >= 0 && num <= 255;
    }
};