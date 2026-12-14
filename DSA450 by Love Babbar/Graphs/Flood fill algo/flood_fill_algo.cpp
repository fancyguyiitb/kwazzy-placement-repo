#include <bits/stdc++.h>
class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int n = image.size();
        int m = image[0].size();

        //visited array to keep track of the visited pixels
        vector<vector<int>> visited(n, vector<int>(m, 0));

        //call dfs to fill the connected pixels with the new color
        floodFillDfs(sr, sc, image, color, visited, n, m);

        return image;
    }

    void floodFillDfs(int row, int col, vector<vector<int>>& image, int color, vector<vector<int>>& visited, int n, int m) {
        //mark as visited
        visited[row][col] = 1;

        //store the original color of the pixel
        int originalColor = image[row][col];

        //change the color of the pixel
        image[row][col] = color;

        //all possible moves of the pixel (up, down, left, right)
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for(int i=0; i < 4; i++) {
            int newRow = row + dx[i];
            int newCol = col + dy[i];

            //check if the new pixel is valid and has the same original color and is not visited
            if(
                (newRow >= 0 && newRow < n) && (newCol >= 0 && newCol < m) && 
                (visited[newRow][newCol] == 0) && 
                (image[newRow][newCol] == originalColor)
            ) {
                floodFillDfs(newRow, newCol, image, color, visited, n, m);
            }
        }
    }
};