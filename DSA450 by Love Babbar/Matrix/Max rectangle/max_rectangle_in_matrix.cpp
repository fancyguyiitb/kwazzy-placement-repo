#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int maxArea(vector<vector<int>> &mat) {
        int n = mat.size();
        int m = mat[0].size();

        //create a prefix sum array to store the heights of the histogram
        vector<vector<int>> prefix(n, vector<int>(m, 0));
        for(int col = 0; col < m; col++) {
            int sum = 0;
            for(int row = 0; row < n; row++) {
                if(mat[row][col] == 0) { //if a 0 is encountered, reset the sum to 0
                    sum = 0;
                } else {
                    sum++;
                }
                prefix[row][col] = sum;
            }
        }

        int maxArea = INT_MIN;

        //for each row, calculate the maximum area of the histogram formed by the heights in that row
        for(auto row : prefix) {
            maxArea = max(maxArea, maxRectangleAreaHistogram(row));
        }

        return maxArea;
    }

    int maxRectangleAreaHistogram(vector<int> &heights) {
        int n = heights.size();
        vector<int> next = nse(heights);
        vector<int> prev = pse(heights);

        int maxArea = INT_MIN;
        for(int i = 0; i < n; i++) {
            int l = heights[i];
            if(next[i] == -1) 
                next[i] = n; //if next is -1, convert it to n
            int b = next[i] - prev[i] - 1;

            int area = l * b;
            maxArea = max(maxArea, area);
        }
        return maxArea;
    } 
    //we store indexes instead of values because we need to calculate the width of the rectangle using indexes. The width is calculated as next[i] - prev[i] - 1, where next[i] is the index of the next smaller element and prev[i] is the index of the previous smaller element.
    vector<int> nse(vector<int> &arr) {
        int n = arr.size();
        vector<int> ans(n, -1);
        stack<int> st;
        st.push(-1); //sentinel meaning "boundary reached, no smaller element exists"

        for(int i = n-1; i >= 0; i--) {
            // must check st.top() != -1 BEFORE dereferencing arr[st.top()] — the sentinel -1 isn't
            // a valid array index, so arr[-1] would be an out-of-bounds read (operator[] takes an
            // unsigned size type, so -1 silently becomes a huge index instead of erroring cleanly)
            while(!st.empty() && st.top() != -1 && arr[st.top()] >= arr[i])
                st.pop();

            if(!st.empty())
                ans[i] = st.top(); //either a real index, or -1 (sentinel = "no smaller element")

            st.push(i);
        }

        return ans;
    }

    vector<int> pse(vector<int> &arr) {
        int n = arr.size();
        vector<int> pse(n, -1);
        stack<int> st;
        st.push(-1); //sentinel meaning "boundary reached, no smaller element exists"

        for(int i=0; i < n; i++) {
            // same reasoning as nse(): guard against dereferencing the -1 sentinel
            while(!st.empty() && st.top() != -1 && arr[st.top()] >= arr[i])
                st.pop();

            if(!st.empty())
                pse[i] = st.top();

            st.push(i);
        }
        return pse;
    }
};