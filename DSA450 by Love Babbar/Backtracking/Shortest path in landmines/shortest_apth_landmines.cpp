#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Multi-source BFS: every safe cell in column 0 is a valid starting point (distance 1), so
    // all of them are seeded into the queue together rather than running a separate BFS from
    // each one — this still finds the true shortest path, since BFS naturally explores in
    // increasing-distance order regardless of how many sources it starts from.
    int shortestPath(vector<vector<int>> &mat) {
        int n = mat.size();
        int m = mat[0].size();

        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
        queue<pair<int, int>> q;

        // Start BFS from every safe cell in the first column
        for(int i = 0; i < n; i++) {
            if(isSafe(i, 0, mat)) {
                dist[i][0] = 1;   // path length counts cells
                q.push({i, 0});
            }
        }

        if(q.empty())
            return -1;

        vector<int> dx = {-1, 1, 0, 0};
        vector<int> dy = {0, 0, -1, 1};

        while(!q.empty()) {
            auto [x, y] = q.front();
            q.pop();

            for(int i = 0; i < 4; i++) {
                int newX = x + dx[i];
                int newY = y + dy[i];

                if(isSafe(newX, newY, mat)) {

                    if(dist[newX][newY] > dist[x][y] + 1) {
                        dist[newX][newY] = dist[x][y] + 1;
                        q.push({newX, newY});
                    }
                }
            }
        }

        // Minimum distance to any safe cell in last column
        int ans = INT_MAX;

        for(int i = 0; i < n; i++) {
            if(isSafe(i, m - 1, mat))
                ans = min(ans, dist[i][m - 1]);
        }

        return ans == INT_MAX ? -1 : ans;
    }

    // A cell is only safe to step on if it's itself not a landmine AND none of its 4 neighbors
    // is a landmine either — landmines are assumed to affect adjacent cells too (standard
    // definition for this problem), so merely avoiding the landmine cell itself isn't sufficient.
    bool isSafe(int x, int y, vector<vector<int>> &mat) {
        int n = mat.size();
        int m = mat[0].size();

        // Out of bounds or landmine
        if(x < 0 || x >= n || y < 0 || y >= m || mat[x][y] == 0)
            return false;

        // Check adjacent cells for landmines
        vector<int> dx = {-1, 1, 0, 0};
        vector<int> dy = {0, 0, -1, 1};

        for(int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if(nx >= 0 && nx < n &&
               ny >= 0 && ny < m &&
               mat[nx][ny] == 0) {
                return false;
            }
        }

        return true;
    }
};