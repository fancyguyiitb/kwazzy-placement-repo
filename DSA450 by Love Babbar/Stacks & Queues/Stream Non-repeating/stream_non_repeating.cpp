class Solution {
    public:
      string firstNonRepeating(string &s) {
          queue<char> q;
          unordered_map<char, int> freq;
          string ans;
          
          for(char ch : s) {
              q.push(ch);
              freq[ch]++;
              
              while(!q.empty() && freq[q.front()] > 1)
                  q.pop();
                  
              if(!q.empty())
                  ans += q.front();
                  
              else ans += '#';
          }
          
          return ans;
      }
  };