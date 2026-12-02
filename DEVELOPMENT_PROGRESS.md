# Development progress

Course: **AI-F-1004 — Data Structure and Programming Fundamentals**
Last updated: 2 December 2026

## Phase status

| Phase | State | Notes |
|---|---|---|
| 1. Receive and inventory files | Done | 21 files: 16 course files, 3 books, 1 prompt |
| 2. Source analysis | Done | `AI-F-1004_Source_Analysis_and_Verified_Syllabus.pdf` |
| 3. Academic planning | Done | Five-module structure approved; 110 topics |
| 4. Architecture and design | Done | Static generator, design system, shell, search, progress |
| 5. Content development | Done | All 110 topics across 5 modules |
| 6. Website development | Done | Shell, 5 visualisers, C playground, exam centre, glossary, complexity explorer |
| 7. Testing and QA | Done | 43/43 C programs compiled and run; 122 pages; 0 broken links; visual checks at 1440 px |
| 8. GitHub repository | **Blocked** | GitHub App lacks `Administration: write`; `POST /user/repos` returns 403 |
| 9. Deployment | **Blocked** | Waits on the repository |
| 10. Handover | Pending | |

## Content

| Module | Topics | C programs | Words |
|---|---|---|---|
| 1 Programming Fundamentals in C | 15 | 15 | 9,525 |
| 2 Structures, Functions, Pointers, Recursion | 13 | 7 | 6,400 |
| 3 Algorithms, Complexity, Stacks, Queues | 18 | 6 | 8,300 |
| 4 Dictionaries, Trees, Search Trees, Heaps | 32 | 6 | 12,600 |
| 5 Graphs, Searching, Sorting, Hashing | 32 | 9 | 11,800 |
| **total** | **110** | **43** | **43,603** |

Counts for modules 2–5 are approximate word totals from the build; the build's own figure for the whole
site is 43,603 words.

## Verification performed

- `python3 tools/verify_c.py`: 43 programs, 0 problems — each compiled with
  `-std=c17 -Wall -Wextra -pedantic` and executed; output captured into the pages.
- Link check across all 122 built pages: 0 broken internal links.
- Search index: 110 entries.
- Visual checks with headless Chromium at 1440 px: home, a topic page, the visualiser page, the
  playground, the examination centre and the complexity explorer. Two defects were found and fixed
  (topic ordering from YAML float parsing; a missing element guard in the sorting visualiser).

## Outstanding

1. Create the GitHub repository and push (blocked — see below).
2. Enable GitHub Pages on the `docs/` folder and verify the live URL.
3. Verify the C playground against the deployed site: the compiler needs a real browser with network
   access, which the build sandbox does not have.

## Blocker

The GitHub App installed on this account can read and push to existing repositories, but cannot create
new ones: `POST /user/repos` returns `403 Resource not accessible by integration`. Creating the
repository needs either the App's permissions widened to include repository administration, or an empty
repository created by hand. Everything else is ready to push in one command.
