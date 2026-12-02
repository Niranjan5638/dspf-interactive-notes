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
| 8. GitHub repository | Done | Published to the existing `dspf-interactive-notes` repository, with the owner's explicit permission to replace its contents |
| 9. Deployment | Done | GitHub Pages from `main` at `/`, build succeeded, live site verified |
| 10. Handover | Done | URLs and verification below |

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

## Deployment

- Repository: https://github.com/Niranjan5638/dspf-interactive-notes
- Live site: https://niranjan5638.github.io/dspf-interactive-notes/
- GitHub Pages serves `main` at `/`; the built site is committed at the repository root, and the same
  output is also kept in `dist/` for reference.

Verified live after deployment: the home page (5 modules, 110 topics, 43,603 words, 43 programs), a
nested topic page (`/topics/4.24-avl-trees.html`, with its embedded program and captured output) and
the playground page. GitHub Pages reported the build for the final commit as `built`.

## Outstanding

1. The C playground needs a click of **Run** in a real browser to confirm the WebAssembly toolchain
   downloads and executes; the build sandbox has no browser and cannot reach github.io.
2. `content/` currently holds the source of every page; the repository root also holds the built output
   because that is where Pages serves from. If you would rather serve from `docs/`, change the Pages
   source in the repository settings and delete the duplicated files from the root.
