#include <bits/stdc++.h>
using namespace std;

// Maximum Bipartite Matching (Kuhn's algorithm): n people, m jobs, mat[i][j] == 1 if person i
// can do job j. Each person takes at most one job and each job goes to at most one person;
// return the largest number of people that can be employed. O(n * E) where E = number of 1s.
class Solution {
public:

    // Tries to find a job for `person`, possibly by bumping whoever holds a job to one of their
    // other options (an "augmenting path"). `visited` stops the search from revisiting a job
    // within this one attempt, which also prevents infinite back-and-forth bumping.
    bool dfs(int person,
             vector<vector<int>>& adj,
             vector<int>& match,
             vector<bool>& visited) {

        for(int job : adj[person]) {

            if(visited[job])
                continue;

            visited[job] = true;

            // Job is free OR we can move the person currently
            // occupying this job to some other job
            if(match[job] == -1 ||
               dfs(match[job], adj, match, visited)) {

                match[job] = person;
                return true;
            }
        }

        return false;
    }

    int maximumMatch(vector<vector<int>>& mat) {

        int n = mat.size();
        int m = mat[0].size();

        // Build adjacency list
        vector<vector<int>> adj(n);

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                if(mat[i][j] == 1)
                    adj[i].push_back(j);
            }
        }

        // match[j] = person currently assigned to job j
        vector<int> match(m, -1);

        int matched = 0;

        // Try to match every person. A person who can't be matched now never can be later
        // (later augmentations only reshuffle already-matched people), so one pass is enough.
        for(int person = 0; person < n; person++) {

            // Fresh visited array for this augmenting-path search
            vector<bool> visited(m, false);

            if(dfs(person, adj, match, visited))
                matched++;
        }

        return matched;
    }
};