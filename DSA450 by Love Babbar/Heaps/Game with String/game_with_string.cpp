class Solution {
    public:
        int minValue(string &s, int k) {
            //create a frequency array to store the frequency of each character
            unordered_map<char, int> freq;
            for(char ch : s)
                freq[ch]++;

            //create a max heap to store the frequency of each character
            pripority_queue<int> maxHeap;
            for(auto &it : freq)
                pq.push(it.second);

            //decrement the freq of the character with the highest frequency k times
            while(!pa.empty() && k--) {
                int topFreq = pq.top();
                pq.pop();

                topFreq--;

                if(topFreq > 0)
                    pq.push(topFreq);
            }

            //calculate the sum of squares of the frequencies of the characters
            int sum = 0;
            while(!pq.empty()) {
                int freq = pq.top();
                pq.pop();
                sum += freq * freq;
            }

            return sum;
        }
};