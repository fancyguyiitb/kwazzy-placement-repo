#include <bits/stdc++.h>
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        //create a queue and push the beginWord into it, also create a set from the wordList for O(1) lookup
        queue<string> q;
        q.push(beginWord);
        unordered_set<string> st(wordList.begin(), wordList.end());
        //after pushing into the queue, we can erase the beginWord from the set to avoid cycles
        st.erase(beginWord);
        int level = 1; //initialize the level to 1, as we start from the beginWord

        while(!q.empty()) {
            int size = q.size(); //to track which level we are on, we will process all the words in the current level before moving to the next level
            for(int i = 0; i < size; i++) {
                string curr = q.front();
                q.pop();

                //check if the current word is equal to the endWord
                if(curr == endWord) {
                    return level; //return current level as the answer, as we have found the endWord
                }

                //change each character of the current word to all possible characters from 'a' to 'z'
                for(int j = 0; j < curr.size(); j++) {
                    char ogChar = curr[j];
                    for(char ch = 'a'; ch <= 'z'; ch++) {
                        curr[j] = ch;
                        //check if word present in the set or not
                        if(st.find(curr) != st.end()) {
                            q.push(curr);
                            st.erase(curr);
                        }
                        curr[j] = ogChar; //backtrack to the original character after processing
                    }
                }
            }
            level++;
        }
        //if we reach here that means we didn't find the endWord in the wordList
        return 0;
    }
};