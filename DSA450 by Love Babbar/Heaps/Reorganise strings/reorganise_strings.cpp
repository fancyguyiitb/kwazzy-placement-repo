class Solution {
    public:
        string reorganizeString(string s) {
            string ans;
            //create a freq map
            unordered_map<char, int> freq;
            for(char ch : s)
                freq[ch]++;
    
            //create maxheap and store all freqs along with chars
            priority_queue<pair<int, char>> pq;
            for(auto &it : freq)
                pq.push({it.second, it.first});
    
            while(pq.size() > 1) {
                auto [freq1, ch1] = pq.top(); pq.pop();
                auto [freq2, ch2] = pq.top(); pq.pop();
    
                ans += ch1; freq1--;
                ans += ch2; freq2--;
    
                if(freq1 > 0 )
                    pq.push({freq1, ch1});
                if(freq2 > 0 )
                    pq.push({freq2, ch2});
            }
    
            //if pq not empty yet, the last element mut have a freq of 1
            if(!pq.empty()) {
                if(pq.top().first > 1)
                    return "";
    
                //else, append that char to the answer
                ans += pq.top().second;
            }
    
            return ans;
        }
    };