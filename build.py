#!/usr/bin/env python3
"""Static site generator for AI-F-1004.

Content lives in content/ as Markdown with YAML front matter. Nothing is
rendered by hand: pages, navigation, the search index and the verified-code
blocks are all produced from that source.
"""
from __future__ import annotations

import html
import json
import re
import shutil
import sys
from pathlib import Path

import markdown
import yaml
from jinja2 import Environment, FileSystemLoader, select_autoescape
from markdown.extensions.toc import slugify

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "dist"
SITE = {
    "title": "Data Structure and Programming Fundamentals",
    "code": "AI-F-1004",
    "tagline": "A complete study platform for the AI-F-1004 course",
}

PROGS = json.loads((ROOT / "progs.json").read_text()) if (ROOT / "progs.json").exists() else {}

# --------------------------------------------------------------------------
# C highlighting. Pygments emits <span class="k">, <span class="c1"> and so
# on; the colours for those classes live in the stylesheet, once per theme.
# --------------------------------------------------------------------------
from pygments import highlight
from pygments.formatters import HtmlFormatter
from pygments.lexers import CLexer

FMT = HtmlFormatter(nowrap=True)
LEXER = CLexer()


def hl_c(code: str) -> str:
    return highlight(code, LEXER, FMT)


# --------------------------------------------------------------------------
# Markdown preprocessor.
# --------------------------------------------------------------------------
FENCE = re.compile(r"^```(\w+)([^\n]*)\n(.*?)^```\s*$", re.M | re.S)
CALLOUTS = {
    "note": ("Note", "i"),
    "tip": ("Tip", "check"),
    "warn": ("Careful", "alert"),
    "exam": ("Examination point", "star"),
    "definition": ("Definition", "book"),
    "theorem": ("Theorem", "proof"),
    "history": ("Where this comes from", "clock"),
}


def md(text: str) -> str:
    return markdown.markdown(text, extensions=["extra", "sane_lists", "attr_list",
                                               "toc", "md_in_html"])


def program_block(path: str) -> str:
    entry = PROGS.get(path)
    src = (ROOT / path).read_text() if (ROOT / path).exists() else ""
    if entry is None or entry.get("status") != "ok":
        raise SystemExit(f"refusing to publish unverified program: {path}")
    code = hl_c(src)
    name = Path(path).name
    stdin = entry.get("stdin") or ""
    stdin_html = (
        f'<div class="runline"><span class="runlabel">stdin</span>'
        f'<code>{html.escape(stdin.strip())}</code></div>' if stdin.strip() else ""
    )
    out = html.escape(entry.get("stdout", "").rstrip())
    return f"""<figure class="program" id="prog-{name.replace('.', '-')}">
  <figcaption>
    <span class="prog-name">{name}</span>
    <span class="badge badge-verified" title="Compiled with gcc-compatible C17, -Wall -Wextra -pedantic, and run">compiled &amp; run</span>
    <button class="copy" type="button" data-copy="prog-{name.replace('.', '-')}">Copy</button>
  </figcaption>
  <pre class="code"><code class="language-c">{code}</code></pre>
  {stdin_html}
  <div class="runline"><span class="runlabel">output</span></div>
  <pre class="code output">{out}</pre>
</figure>"""


def build_blocks(text: str) -> str:
    blocks: list[str] = []

    def stash(fragment: str) -> str:
        blocks.append(fragment)
        return f"\n\n@@BLOCK{len(blocks) - 1}@@\n\n"

    def repl(m: re.Match) -> str:
        kind, args, body = m.group(1), m.group(2).strip(), m.group(3)
        body = body.rstrip("\n")
        if kind == "c":
            ref = body.strip()
            if ref.startswith("@@ "):
                return stash(program_block(ref[3:].strip()))
            title = args.replace("title=", "").strip('"') if args else ""
            cap = f'<figcaption><span class="prog-name">{html.escape(title)}</span>' \
                  f'<span class="badge">illustrative</span></figcaption>' if title else ""
            return stash(f'<figure class="program">{cap}<pre class="code"><code class="language-c">'
                         f'{hl_c(body)}</code></pre></figure>')
        if kind in ("pseudocode", "output", "text"):
            return stash(f'<pre class="code {kind}"><code>{html.escape(body)}</code></pre>')
        if kind in CALLOUTS:
            label, icon = CALLOUTS[kind]
            return stash(f'<div class="callout callout-{kind}"><div class="callout-head">'
                         f'<span class="callout-label">{label}</span></div>'
                         f'<div class="callout-body">{md(body)}</div></div>')
        return m.group(0)

    text = FENCE.sub(repl, text)
    body = md(text)
    for i, frag in enumerate(blocks):
        body = body.replace(f"<p>@@BLOCK{i}@@</p>", frag).replace(f"@@BLOCK{i}@@", frag)
    return body


def plain(text: str) -> str:
    """Strip markup for summaries and the search index."""
    t = re.sub(r"```.*?```", " ", text, flags=re.S)
    t = re.sub(r"[#>*`_|\[\]()]", " ", t)
    return re.sub(r"\s+", " ", t).strip()


# --------------------------------------------------------------------------
# Content model
# --------------------------------------------------------------------------
def load_modules():
    mods = yaml.safe_load((ROOT / "content" / "modules.yml").read_text())
    for m in mods:
        mdir = ROOT / "content" / f"module-{m['number']}"
        topics = []
        if mdir.is_dir():
            for f in sorted(mdir.glob("*.md")):
                raw = f.read_text()
                _, fm, body = raw.split("---", 2)
                meta = yaml.safe_load(fm)
                slug = f.stem
                meta["order"] = str(meta["order"])
                topics.append({
                    **meta,
                    "slug": slug,
                    "url": f"topics/{slug}.html",
                    "body": body,
                    "raw": body,
                    "words": len(plain(body).split()),
                })
            topics.sort(key=lambda t: [int(p) for p in str(t["order"]).split(".")])
        m["topics"] = topics
        m["count"] = len(topics)
        m["words"] = sum(t["words"] for t in topics)
    return mods


def main() -> None:
    env = Environment(loader=FileSystemLoader(str(ROOT / "templates")),
                      autoescape=select_autoescape(["html"]))
    env.filters["plain"] = plain
    mods = load_modules()

    flat = [(m, t) for m in mods for t in m["topics"]]
    for i, (m, t) in enumerate(flat):
        t["prev"] = flat[i - 1][1] if i > 0 else None
        t["next"] = flat[i + 1][1] if i + 1 < len(flat) else None

    if OUT.exists():
        shutil.rmtree(OUT)
    OUT.mkdir(parents=True)
    shutil.copytree(ROOT / "static", OUT / "static")

    total = sum(m["count"] for m in mods)
    ctx = {"site": SITE, "modules": mods, "total_topics": total,
           "prog_count": len(PROGS),
           "total_words": sum(m["words"] for m in mods)}

    def write(path: str, template: str, **extra):
        p = OUT / path
        p.parent.mkdir(parents=True, exist_ok=True)
        depth = path.count("/")
        cur = extra.pop("current", None)
        p.write_text(env.get_template(template).render(
            root="../" * depth, current=cur, **ctx, **extra))

    write("index.html", "home.html", active="home")

    glossary = yaml.safe_load((ROOT / "data" / "glossary.yml").read_text())
    exam = yaml.safe_load((ROOT / "data" / "exam.yml").read_text())
    write("visualiser.html", "tools.html", active="tools")
    write("playground.html", "playground.html", active="tools")
    write("complexity.html", "complexity.html", active="tools")
    write("exam.html", "exam.html", active="exam", exam=exam)
    write("glossary.html", "glossary.html", active="exam", glossary=glossary)
    write("references.html", "references.html", active="exam")

    for m in mods:
        write(f"modules/module-{m['number']}.html", "module.html", module=m,
              active=f"m{m['number']}")

    for m, t in flat:
        body = build_blocks(t["raw"])
        write(t["url"], "topic.html", topic=t, module=m, body=body, current=t,
              active=f"m{m['number']}",
              headings=re.findall(r"<h2 id=\"([^\"]+)\">(.*?)</h2>", body))

    # search index
    index = []
    for m, t in flat:
        text = plain(t["raw"])
        index.append({"t": t["title"], "o": str(t["order"]), "m": m["number"],
                      "mt": m["title"], "u": t["url"], "s": t.get("summary", ""),
                      "x": text[:900]})
    (OUT / "search-index.json").write_text(json.dumps(index, ensure_ascii=False))
    (OUT / "static" / "search-index.json").write_text(json.dumps(index, ensure_ascii=False))

    print(f"built {total} topics, {len(mods)} modules, "
          f"{sum(m['words'] for m in mods):,} words -> {OUT}")


if __name__ == "__main__":
    main()
