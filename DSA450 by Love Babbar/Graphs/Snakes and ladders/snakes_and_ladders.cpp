#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        //store the values in a 1D array
        vector<int> arr(n * n + 1);
        bool leftToRight = true;
        int index = 1;
        //board is given like a normal 2D array
        for (int i = n - 1; i >= 0; i--) {
            if (leftToRight) {
                for (int j = 0; j < n; j++) {
                    arr[index++] = board[i][j];
                }
            } else {
                for (int j = n - 1; j >= 0; j--) {
                    arr[index++] = board[i][j];
                }
            }
            leftToRight = !leftToRight;
        }

        //visited array to keep track of visited cells
        vector<bool> visited(n * n + 1, false);

        int moves = 0;
        int start = 1;
        int end = n * n;
        
        queue<int> q;
        q.push(start);
        visited[start] = true;

        //do bfs
        while(!q.empty()) {
            int size = q.size();
            // `size` here is the int snapshotted above, not a function call — use it directly
            for(int i = 0; i < size; i++) {
                int curr = q.front();
                q.pop();

                if(curr == end) {
                    return moves;
                }

                //check all possible moves from the current cell
                for(int dice = 1; dice <= 6; dice++) {
                    int next = curr + dice;
                    //check for out of bounds
                    if(next > end) {
                        continue;
                    }
                    //check if the next cell has a snake or ladder, if it does, move to the destination cell, but dont follow the subseuqent snakes or ladders
                    if(arr[next] != -1) {
                        next = arr[next];
                    }
                    if(!visited[next]) {
                        visited[next] = true;
                        q.push(next);
                    }
                }
            }
            moves++;
        }

        return -1;
    }
};