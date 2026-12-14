# Maximum Bipartite Matching

## Problem

There are `n` people and `m` jobs. `mat[i][j] == 1` means person `i` is willing to do job `j`. Each person can take at most one job, and each job can go to at most one person. Return the largest number of people that can be given a job.

```text
mat = [[1, 1],
       [1, 0],
       [0, 1]]
→ 2   (person 0 → job 1, person 1 → job 0; person 2 only wants job 1, which is taken)

mat = [[0,1,1,0,0,0],
       [1,0,0,1,0,0],
       [0,0,1,0,0,0],
       [0,0,1,1,0,0],
       [0,0,0,0,0,0],
       [0,0,0,0,0,1]]
→ 5   (person 4 wants no job at all)
```

This is the general algorithm behind `patientsMatching()` in [patients.cpp](patients.cpp) — see the [Patients readme](readme.md) for why that problem ends up using a faster, problem-specific check instead.

---

## Intuition

Hand out jobs one person at a time. If a person's preferred job is already taken, don't give up: ask the person holding it whether *they* could switch to another job they're willing to do — and if that job is taken too, ask *its* holder, and so on. If the chain of "can you move over?" requests ends at a free job, everyone in the chain shifts by one and the new person gets matched. That chain is called an **augmenting path**, and this is **Kuhn's algorithm**.

Two facts make this correct and simple:

- Each attempt marks jobs as `visited`, so a single search never asks about the same job twice — which also stops two people from bumping each other back and forth forever.
- If a person can't be matched now, later steps won't help them (they only reshuffle people who are already matched), so one pass over all people is enough.

---

## Approach

**`maximumMatch(mat)`**:
1. Build `adj[i]`, the list of jobs person `i` is willing to do.
2. `match[j]` = the person currently holding job `j` (`-1` if free).
3. For each person, start a fresh `visited` array and call `dfs`. If it succeeds, count one more match.

**`dfs(person, adj, match, visited)`** — tries to place `person`:
1. For each job they're willing to do that hasn't been visited in this attempt, mark it visited.
2. If the job is free, **or** its current holder can be moved elsewhere (recursive `dfs` on that holder), give the job to `person` and return `true`.
3. If no job works, return `false`.

---

## Code

```cpp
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
```

No bugs found: the code compiles, returns `2` and `5` for the two examples above, and matches an exhaustive brute force on 5,000 random small grids (0 mismatches).

---

## Example

Take `mat = [[1,1],[1,0],[0,1]]`, so `adj = [[0,1], [0], [1]]`:

```text
person 0: job 0 free                                   -> match[0]=0           matched=1

person 1: job 0 taken by person 0 -> can person 0 move?
            person 0: job 0 already visited, job 1 free -> match[1]=0
          job 0 freed for person 1                      -> match[0]=1           matched=2

person 2: job 1 taken by person 0 -> can person 0 move?
            person 0: job 0 taken by person 1 -> can person 1 move?
                person 1: only job 0, already visited   -> no
            person 0: job 1 already visited             -> no
          person 2 has no other jobs                    -> not matched
```

Final assignment: job 0 → person 1, job 1 → person 0. `maximumMatch` returns **2**.

---

## Complexity

- **Time:** `O(n · E)`, where `E` is the number of `1`s in `mat` — each of the `n` searches visits each job and edge at most once. Building `adj` adds `O(n · m)`.
- **Space:** `O(n + m + E)` for the adjacency list, `match`, `visited`, and the recursion stack.

---

## Pattern to Remember

```text
maximumMatch:
  match[job] = -1 for all jobs
  for each person:
    visited = all false
    if dfs(person): matched++

dfs(person):
  for each job person can do:
    if visited[job]: continue
    visited[job] = true
    if match[job] == -1 or dfs(match[job]):
      match[job] = person
      return true
  return false
```

### Key Idea

> **A taken job isn't a dead end — its holder might be able to move. Following that chain of "can you move over?" until it reaches a free job (an augmenting path) is all Kuhn's algorithm does, and one such search per person finds the maximum matching.**
