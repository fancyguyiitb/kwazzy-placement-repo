# Word Ladder

Given a `beginWord`, an `endWord`, and a `wordList`, finds the length of the **shortest transformation sequence** from `beginWord` to `endWord`, where each step changes exactly one letter and every intermediate word must exist in `wordList`. Returns `0` if no such sequence exists.

## Class: `Solution`

| Member | Description |
|---|---|
| `int ladderLength(string beginWord, string endWord, vector<string>& wordList)` | Runs a level-by-level BFS starting from `beginWord`, generating every possible one-letter-changed variant of each word to discover its graph neighbors, and returns the level at which `endWord` is reached. |

## Intuition

This is a shortest-path problem on an **implicit graph**: each word is a node, and an edge connects two words that differ in exactly one letter position. Since every edge has the same "cost" (one transformation step), BFS is exactly the right tool — the level at which a word is first reached is guaranteed to be the fewest possible transformations needed to reach it (the same reasoning used throughout this repo's other unweighted shortest-path solutions, e.g. [Minimum Steps by Knight](../Min%20steps%20by%20knight/README.md)).

The clever part is *how* neighbors are found. Rather than comparing the current word against every other word in `wordList` to check "does this differ by exactly one letter?" (which would be O(wordList.size() × wordLength) per word), the code instead **generates** every possible one-letter variant of the current word directly — for each position, try all 26 letters — and checks each candidate against a hash set in O(1) (amortized). For a word of length `L`, that's `26·L` generated candidates per word, independent of how large `wordList` is — much cheaper when the word list is large relative to word length.

Removing a word from the set (`st.erase(...)`) the moment it's discovered serves as the "visited" marker — it prevents the same word from being re-enqueued later via a different one-letter change, and also means later searches naturally skip it (`st.find` returns "not found" for anything already erased).

## How it works

1. Build a hash set `st` from `wordList`, and remove `beginWord` from it if present (so it's never treated as an intermediate word to revisit).
2. Push `beginWord` onto the queue; `level` starts at `1` (counting `beginWord` itself as the first word in the sequence).
3. Process the queue **one full level at a time** (capturing `q.size()` before the inner loop, so only words already queued at the start of this round belong to this round):
   - Dequeue a word `curr`; if it equals `endWord`, return the current `level` — this word was reached in exactly this many steps.
   - Otherwise, for every position `j` in `curr` and every letter `a`–`z`, temporarily substitute that letter in, and check whether the resulting word is in `st`. If so, it's an undiscovered neighbor — enqueue it and erase it from `st` (marking it visited). Restore the original character before moving to the next letter/position.
4. After a full level is processed, increment `level` — everything enqueued during this round is exactly `level` steps from `beginWord`.
5. If the queue empties without ever finding `endWord`, no valid transformation sequence exists — return `0`.

## Dry run

`beginWord = "hit"`, `endWord = "cog"`, `wordList = ["hot","dot","dog","lot","log","cog"]` (the canonical LeetCode example; expected answer `5`)

| Level | Dequeued | Match? | Newly discovered (pushed & erased from `st`) |
|---|---|---|---|
| 1 | `hit` | no | `hot` (changing position 1: `h_t` → `hot`) |
| 2 | `hot` | no | `dot`, `lot` (changing position 0: `d_t`... → `dot`, `lot`) |
| 3 | `dot` | no | `dog` (changing position 2: `do_` → `dog`) |
| 3 | `lot` | no | `log` (changing position 2: `lo_` → `log`) |
| 4 | `dog` | no | `cog` (changing position 0: `_og` → `cog`) |
| 4 | `log` | no | — (`cog` already discovered/erased this level, via `dog`) |
| 5 | `cog` | **yes** | return `5` |

`ladderLength` returns `5`, matching one shortest transformation `hit → hot → dot → dog → cog` (the equally-short `hit → hot → lot → log → cog` also exists, but BFS returns the length either way, not a specific path).

## Complexity

- Time: O(N · L · 26) — for each of up to `N = wordList.size()` words ever enqueued, generating all one-letter variants costs `L` positions × `26` letters, with an O(L) hash-set lookup per candidate (word hashing/comparison), so more precisely O(N · L² · 26)
- Space: O(N · L) for `st` and the queue
