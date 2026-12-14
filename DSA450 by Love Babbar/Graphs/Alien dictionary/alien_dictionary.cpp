#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    string findOrder(vector<string> &words) {
        //words is lexicographically sorted
        //we have to find the order of characters in alien language

        //create adj list for characters
        vector<vector<char>> adj(26);
        set<vector<char>> edges; //to avoid duplicate edges
        vector<int> indegree(26, 0);
        vector<int> present(26, 0); //to check if a character is present in the words or not
        for(auto word: words) {
            for(auto ch: word) {
                present[ch - 'a'] = 1;
            }
        }

        //we compare all adjacent words and find the first character which is different
        int n = words.size();
        for(int i=0; i < n-1; i++) {
            // Find the first different character between words[i] and words[i+1]
            int j = 0;
            string word1 = words[i];
            string word2 = words[i+1];
            while(j < word1.size() && j < word2.size() && word1[j] == word2[j]) {
                j++;
            }

            //edge case: no differeing character found and words[i] is longer than words[i+1], then the order is invalid
            if(j == word2.size() && j < word1.size()) {
                return "";
            }

            if(j < word1.size() && j < word2.size()) {
                // Add an edge from word1[j] to word2[j], if not already present
                if(edges.find({word1[j], word2[j]}) == edges.end()) {
                    //insert into adj list
                    adj[word1[j] - 'a'].push_back(word2[j]);
                    //insert into edges set
                    edges.insert({word1[j], word2[j]});
                    //update indegree of word2[j]
                    indegree[word2[j] - 'a']++;
                }
            }
        }
            
        //push all chars with indegree 0 into queue and do bfs
        string result = "";
        queue<char> q;
    
        for(int i=0; i < 26; i++) {
            if(present[i] && indegree[i] == 0) {
                q.push(i + 'a'); //since que is of char type, we need to convert int to char
            }
        }
    
        while(!q.empty()) {
            char ch = q.front();
            q.pop();
    
            result += ch;
    
            for(auto nbr : adj[ch - 'a']) {
                indegree[nbr - 'a']--;
                if(indegree[nbr - 'a'] == 0) {
                    q.push(nbr);
                }
            }
        }
    
        //if result length is not equal to number of present characters, then there is a cycle in the graph
        int presentCount = 0;
        for(int i=0; i < 26; i++) {
            if(present[i]) {
                presentCount++;
            }
        }
        return result.length() == presentCount ? result : "";
    }

};