#!/usr/bin/env python3
"""Diff two og-smoke.php JSON outputs: compare.py d7.json backdrop.json"""
import json, sys
a = json.load(open(sys.argv[1]))
b = json.load(open(sys.argv[2]))
diffs = 0
def walk(x, y, path):
    global diffs
    if isinstance(x, dict) or isinstance(y, dict):
        x = x if isinstance(x, dict) else {}
        y = y if isinstance(y, dict) else {}
        for k in sorted(set(x) | set(y)):
            walk(x.get(k), y.get(k), path + [k])
    elif x != y:
        diffs += 1
        print(" / ".join(path) + ":  D7 " + json.dumps(x) + "  Backdrop " + json.dumps(y))
walk(a, b, [])
print("%d difference(s)" % diffs)
sys.exit(1 if diffs else 0)
