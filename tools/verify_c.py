#!/usr/bin/env python3
"""Compile and run every C program in the site, and record the result.

Nothing reaches a page unless it appears in progs.json with status "ok".
"""
import json, os, pathlib, subprocess, sys

ZIG = os.path.join(os.path.dirname(__import__("ziglang").__file__), "zig")
ROOT = pathlib.Path(__file__).resolve().parent.parent
STDIN = json.loads((ROOT / "c" / "stdin.json").read_text()) if (ROOT / "c" / "stdin.json").exists() else {}
ARGS = json.loads((ROOT / "c" / "args.json").read_text()) if (ROOT / "c" / "args.json").exists() else {}

manifest, failures = {}, []
for src in sorted((ROOT / "c").rglob("*.c")):
    rel = str(src.relative_to(ROOT))
    exe = "/tmp/prog_bin"
    cc = subprocess.run([ZIG, "cc", "-std=c17", "-Wall", "-Wextra", "-pedantic",
                         "-O1", "-o", exe, str(src)],
                        capture_output=True, text=True)
    entry = {"path": rel, "status": "ok", "warnings": cc.stderr.strip()}
    if cc.returncode != 0:
        entry["status"] = "compile-error"
        entry["stderr"] = cc.stderr.strip()
        failures.append(rel)
    else:
        feed = STDIN.get(rel, "")
        argv = ARGS.get(rel, [])
        run = subprocess.run([exe] + argv, input=feed, capture_output=True, text=True, timeout=20)
        entry["stdout"] = run.stdout
        entry["stderr"] = run.stderr.strip()
        entry["exit"] = run.returncode
        entry["stdin"] = feed
        entry["argv"] = argv
        if run.returncode != 0:
            entry["status"] = "run-error"
            failures.append(rel)
        if cc.stderr.strip():
            entry["status"] = "warned"
            failures.append(rel)
    manifest[rel] = entry

(ROOT / "progs.json").write_text(json.dumps(manifest, indent=1))
print(f"{len(manifest)} programs, {len(failures)} problem(s)")
for f in failures:
    print("  !", f, manifest[f]["status"])
    print("   ", (manifest[f].get("warnings") or manifest[f].get("stderr") or "")[:400])
sys.exit(1 if failures else 0)
