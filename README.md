# AI-F-1004 — Data Structure and Programming Fundamentals

An interactive study platform for the university course **AI-F-1004**. Notes, C programs,
visualisations and examination material, built from the sixteen course files and the three
reference books supplied with the course.

## What is here

```
site/
  build.py              static site generator (Python, Jinja2, Markdown)
  content/
    modules.yml         the five-module structure: titles, objectives, sources
    module-N/*.md       one Markdown file per topic, with YAML front matter
  templates/            base, home, module, topic
  static/
    css/site.css        the whole design system: tokens, layout, components, dark theme
    js/site.js          theme, mobile navigation, search, progress
  c/
    module-N/*.c        every C program shown on the site, as a real compilable file
    stdin.json          the input fed to programs that read stdin
  tools/verify_c.py     compiles and runs every program, writes progs.json
  progs.json            the manifest the build reads; nothing ships without an entry
  dist/                 the built site — open dist/index.html
```

## Build

```sh
pip install jinja2 markdown pygments pyyaml ziglang   # ziglang supplies a C compiler
python3 tools/verify_c.py        # compile and run every C program
python3 build.py                 # render dist/
python3 -m http.server -d dist 8000
```

`tools/verify_c.py` fails the build if any program does not compile cleanly under
`-std=c17 -Wall -Wextra -pedantic` or exits non-zero. `build.py` refuses to render a topic that
references a program missing from `progs.json`, so no unverified code can reach a page.

## How a topic is written

Each file in `content/module-N/` starts with front matter:

```yaml
---
title: "Arrays: Storage and Indexing"
order: "1.10"
summary: "One sentence, used on cards and in search results."
sources: ["Balagurusamy §4.3-4.4", "lec-01 slides 7-12"]
---
```

The body is Markdown, with these extra fenced blocks:

| Fence | Renders as |
|---|---|
| ` ```c @@ c/module-1/09-array-addresses.c ` | the file's source, highlighted, plus its real captured output and a "compiled & run" badge |
| ` ```c title="…" ` | an illustrative snippet, labelled as not compiled |
| ` ```pseudocode ` | pseudocode panel |
| ` ```definition `, ` ```theorem `, ` ```note `, ` ```warn `, ` ```tip `, ` ```exam ` | callouts |

## Design

One accent colour, a warm paper background, a serif for reading and a sans for the interface.
Light and dark themes; both defined as token sets at the top of `static/css/site.css`.
No CSS framework, no JavaScript framework, no build step for the front end — the site is plain
HTML, one stylesheet and one script, so it deploys anywhere static files are served.

## Live site

- **Published:** https://niranjan5638.github.io/dspf-interactive-notes/
- **Repository:** https://github.com/Niranjan5638/dspf-interactive-notes

The built site is committed at the repository root, because that is the folder GitHub Pages serves.

## Status

Complete: 110 topics across five modules, 43 compiled and executed C programs, five interactive
visualisers, a browser C playground, an examination centre with 61 questions, a glossary of 48 terms
and a complexity explorer. `docs/` holds the built site, which is what GitHub Pages serves.

See `DEVELOPMENT_PROGRESS.md` for the verification log and the deployment blocker.
