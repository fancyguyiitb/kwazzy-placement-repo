#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int minSteps(int m, int n, int d) {
        // visited[a][b] = has the state "jug1 holds a litres, jug2 holds b litres" already been
        // dequeued and expanded? Every (a, b) pair is bounded by the jug capacities, so a dense
        // (m+1) x (n+1) table is a valid, simple hash for this specific state space.
        vector<vector<int>> visited(m + 1, vector<int>(n + 1, 0));


        //create a queue for bfs
        queue<vector<int>> q;
        q.push({0, 0, 0}); //{jug1, jug2, steps}

        while(!q.empty()) {
            int jug1 = q.front()[0];
            int jug2 = q.front()[1];
            int steps = q.front()[2];
            q.pop();

            //if we have already visited this state, continue
            // (states can be pushed onto the queue multiple times via different operations before
            // any of those copies is dequeued, since we only mark visited[][] at dequeue time)
            if(visited[jug1][jug2])
                continue;

            //if we have reached the target, return the steps
            // BFS explores level by level (steps increases by exactly 1 per push), so the first
            // time any state with d litres in a jug is dequeued, `steps` is guaranteed minimal
            if(jug1 == d || jug2 == d)
                return steps;

            //mark this state as visited
            visited[jug1][jug2] = 1;

            //try all possible operations
            // every jug-pouring puzzle move reduces to these 6 primitives; from any state, trying
            // all 6 and letting BFS prune the search covers every reachable state exhaustively

            //1. Fill jug1 completely from the tap
            q.push({m, jug2, steps + 1});
            //2. Fill jug2 completely from the tap
            q.push({jug1, n, steps + 1});
            //3. Empty jug1 into jug2 (jug1 -> jug2), capped by jug2's remaining capacity (n - jug2)
            if(jug1 + jug2 <= n)
                q.push({0, jug1 + jug2, steps + 1});
            else
                q.push({jug1 - (n - jug2), n, steps + 1});
            //4. Empty jug2 into jug1 (jug2 -> jug1), capped by jug1's remaining capacity (m - jug1)
            if(jug1 + jug2 <= m)
                q.push({jug1 + jug2, 0, steps + 1});
            else
                q.push({m, jug2 - (m - jug1), steps + 1});
            //5. Empty jug1 out onto the ground
            q.push({0, jug2, steps + 1});
            //6. Empty jug2 out onto the ground
            q.push({jug1, 0, steps + 1});
        }
        return -1;
    }
};