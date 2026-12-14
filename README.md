# Placement Prep

My notes and solutions from preparing for campus placements: DSA problems in C++ with a write-up for each, plus revision notes for the CS theory subjects that come up in OAs and interviews (OS, DBMS, Computer Networks, OOP).

## Credits

Most of the problem lists, approaches and theory here follow the work of these creators. Their free content made this repo possible, so please check them out:

- **Love Babbar**: the [DSA450 sheet](https://www.youtube.com/@LoveBabbar) and his lecture series. The whole `DSA450 by Love Babbar/` folder follows his sheet.
- **Striver (Raj Vikramaditya)**: [takeUforward](https://takeuforward.org/) and [his YouTube channel](https://www.youtube.com/@takeUforward). Many of the approaches and explanations here come from his videos.
- **Hitesh Choudhary**: [Chai aur Code](https://www.youtube.com/@chaiaurcode). The Java OOP notes in particular.

The code and write-ups are my own notes on what I learned from them. Any mistakes are mine, not theirs.

## What's inside

```
.
├── DSA450 by Love Babbar/     # ~315 C++ solutions, one folder per problem
│   ├── Arrays/                # each problem folder has a .cpp file and a readme.md
│   ├── Matrix/
│   ├── Strings/
│   ├── Searching & Sorting/
│   ├── Linked Lists/
│   ├── Stacks & Queues/
│   ├── Binary Trees/
│   ├── BSTs/
│   ├── Heaps/
│   ├── Greedy/
│   ├── Backtracking/
│   ├── Graphs/                # Graphs/Theory/ covers the standard algorithms (BFS, DFS,
│   │                          #   Dijkstra, Bellman-Ford, topo sort, Tarjan, etc.)
│   ├── DP/
│   ├── LECTURE NOTES/         # handwritten topic-wise PDF notes
│   └── DSA450.xlsx            # the sheet, used as a progress tracker
└── Theory/
    ├── OS/                    # lecture-wise PDFs, plus the classic synchronisation problems
    ├── DBMS/                  # ER model and SQL through to sharding, CAP and replication
    ├── Networks/              # from the HTTP request journey to TCP, DNS, HTTP/2-3 and TLS
    └── OOPS/                  # C++ and Java OOP notes, plus small C++ examples
```

Each problem's `readme.md` usually covers the problem statement, the intuition, the approach, complexity, and any bugs I hit along the way. Most of them end with a one-line key takeaway.

If you're short on time, `OS/`, `DBMS/` and `Networks/` each have a `*_Combined_Revision_Notes.pdf` for a quick pass before an interview.

## Running the code

The solutions are mostly written in LeetCode/GFG style (a `class Solution` or a single function), so the easiest way to run one is to paste it into the matching problem on LeetCode or GeeksforGeeks. To compile locally:

```bash
g++ -std=c++17 -O2 file.cpp -o file && ./file
```

Almost none of the files have a `main()`, so you'll need to add a small one to run them on their own.

## Contributing

Spotted a bug or a better approach? Open an issue or a PR.
