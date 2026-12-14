# Alien Dictionary

Given a list of words from an alien language, **sorted lexicographically according to that language's (unknown) alphabet order**, determines one valid ordering of the alphabet's characters that's consistent with the given sorted list — or `""` if no valid ordering exists. Solved as a [topological sort](../Theory/Topological%20Sort%20%28V.%20Imp.%29/Using%20BFS/README.md) (Kahn's algorithm) over a "comes before" graph built by comparing adjacent words.

## Class: `Solution`

| Member | Description |
|---|---|
| `string findOrder(vector<string> &words)` | Builds a character-precedence graph from adjacent word comparisons, detects the "longer word is a prefix-extension of a shorter one but listed first" invalid case, then runs Kahn's algorithm to produce (and validate) a topological order of the characters. |

## Intuition

If the word list is genuinely sorted by *some* alphabet order, then for any two **adjacent** words, the first position where they differ tells you a direct fact about that order: whichever character appears there in the earlier word must come before whichever character appears there in the later word (everything before that position is identical, so it's precisely that one character pair that decided which word sorts first). Collecting one such "comes before" edge from every adjacent word pair builds a directed graph over the (at most 26) letters actually used — and a valid alphabet order exists if and only if that graph is a DAG, in which case *any* topological order of it is a valid answer (the same idea used throughout this repo's other topological-sort problems, like [Prerequisite Tasks](../Prerequisite%20Tasks/README.md) and [Earliest Completion Time of Jobs](../Earliest%20Completion%20Time%20of%20Jobs/README.md)).

There's one situation comparing adjacent words *can't* catch via a differing character: if one word is a strict prefix of the next but listed in the **wrong** order (the longer one first, e.g. `"abc"` immediately followed by `"ab"`), no character-level contradiction is visible — yet no valid dictionary order could ever produce that sequence (a shorter word that's a strict prefix of a longer one must sort first). This has to be checked explicitly, since it doesn't leave a trace in the character graph itself.

## How it works

1. **Track which characters actually appear** across all words into `present[26]`, so the algorithm only reports on and requires an order for characters that were actually seen.
2. **Compare every pair of adjacent words** (`words[i]`, `words[i+1]`) to find the first index `j` where they differ:
   - If no differing character is found before one word runs out, **and** the earlier word (`word1`) is the longer one, that's the invalid prefix-order case described above — return `""` immediately.
   - Otherwise, if a differing character exists at `j`, add the edge `word1[j] -> word2[j]` (meaning `word1[j]` precedes `word2[j]`) — but only if that exact edge hasn't been added before (checked via a `set<vector<char>>`), since duplicate edges would otherwise inflate `indegree` and break the cycle-detection count at the end.
3. **Kahn's algorithm** over the resulting graph: seed the queue with every *present* character whose `indegree` is `0` (no known predecessor), then repeatedly pop a character, append it to `result`, and decrement the indegree of each of its neighbors — pushing any that drop to `0`.
4. **Validate**: count how many characters are actually `present`. If `result.length()` matches that count, every present character was successfully ordered — return `result`. If it's shorter, some characters never reached indegree `0` — a cycle exists among them, meaning no valid order exists — return `""`.

## Dry run

`words = ["baa", "abcd", "abca", "cab", "cad"]` (a classic example; expected order `"bdac"`)

Comparing adjacent pairs:

| Pair | First difference | Edge added |
|---|---|---|
| `"baa"`, `"abcd"` | index `0`: `'b'` vs `'a'` | `b -> a` |
| `"abcd"`, `"abca"` | index `3`: `'d'` vs `'a'` | `d -> a` |
| `"abca"`, `"cab"` | index `0`: `'a'` vs `'c'` | `a -> c` |
| `"cab"`, `"cad"` | index `2`: `'b'` vs `'d'` | `b -> d` |

Present characters: `{a, b, c, d}`. Adjacency: `b:[a,d]`, `a:[c]`, `d:[a]`, `c:[]`. Indegrees: `a:2` (from `b` and `d`), `b:0`, `c:1` (from `a`), `d:1` (from `b`).

**Kahn's BFS**: seed queue with indegree-`0` present characters → `[b]`.

| Pop | `result` so far | Relax neighbors | New indegree-0 pushes |
|---|---|---|---|
| `b` | `"b"` | `a`: 2→1 (not yet 0); `d`: 1→0 | push `d` |
| `d` | `"bd"` | `a`: 1→0 | push `a` |
| `a` | `"bda"` | `c`: 1→0 | push `c` |
| `c` | `"bdac"` | none | — |

`result = "bdac"`, length `4`, matching `presentCount = 4` (all of `a,b,c,d`) → return `"bdac"`.

## Complexity

- Time: O(N·L + V + E) — comparing all `N` adjacent word pairs costs O(L) each (`L` = max word length), and the Kahn's-algorithm pass over the character graph is O(V + E) with `V <= 26`
- Space: O(V + E) for `adj`, `edges`, `indegree`, plus O(V) for `present`, `result`, and the queue
