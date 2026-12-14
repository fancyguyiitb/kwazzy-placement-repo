# Celebrity Problem

## Problem

Given an `n x n` matrix `mat`:

- `mat[i][j] = 1` → person `i` knows person `j`
- `mat[i][j] = 0` → person `i` does not know person `j`

A **celebrity** is someone who:

1. Knows nobody else.
2. Is known by everybody else.

Return the celebrity's index, otherwise `-1`.

---

## Approach — Stack Elimination

### Key Observation

Take two people `a` and `b`.

- If `a` knows `b` → `a` **cannot** be the celebrity.
- If `a` does NOT know `b` → `b` **cannot** be the celebrity.

Therefore, every comparison eliminates exactly one person.

After repeatedly comparing pairs, only **one candidate** remains.

However, this candidate is only a **possible celebrity**, so we must verify them.

---

## Algorithm

1. Push all people into a stack.
2. While more than one person remains:
   - Pop `a` and `b`.
   - If `mat[a][b] == 1`:
     - `a` knows `b` → eliminate `a`.
     - Push `b`.
   - Otherwise:
     - `a` does not know `b` → `b` cannot be celebrity.
     - Push `a`.
3. The remaining person is the candidate.
4. Verify the candidate's row:
   - They must know nobody → all values must be `0` except diagonal.
5. Verify the candidate's column:
   - Everyone else must know them → all values must be `1` except diagonal.
6. If both checks pass, return the candidate; otherwise return `-1`.

---

## Code

```cpp
class Solution {
  public:
    int celebrity(vector<vector<int>>& mat) {
        int n = mat.size();
        stack<int> st;
        
        // Put all people in the stack
        for(int i = 0; i < n; i++) {
            st.push(i);
        }
        
        // Eliminate people who cannot be the celebrity
        while(st.size() > 1) {
            int a = st.top();
            st.pop();
            
            int b = st.top();
            st.pop();
            
            // a knows b -> a cannot be celebrity
            if(mat[a][b] == 1)
                st.push(b);
            
            // a does not know b -> b cannot be celebrity
            else
                st.push(a);
        }
        
        int candidate = st.top();
        
        // Candidate must know nobody
        for(int i = 0; i < n; i++) {
            if(i != candidate && mat[candidate][i] != 0)
                return -1;
        }
        
        // Everybody must know candidate
        for(int j = 0; j < n; j++) {
            if(j != candidate && mat[j][candidate] != 1)
                return -1;
        }
        
        return candidate;
    }
};