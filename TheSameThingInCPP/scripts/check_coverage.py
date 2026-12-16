#!/usr/bin/env python3
"""Fail unless every executable line of src/*.cpp is covered (reads gcov output)."""
import glob
import sys

missed = []
total = 0
for path in glob.glob("build/*.cpp.gcov"):
    for line in open(path, errors="replace"):
        count, lineno, *_ = line.split(":", 2)
        count = count.strip()
        if count in ("-", ""):
            continue
        total += 1
        if count.startswith("#") or count.startswith("="):
            missed.append(f"{path}:{lineno.strip()}")
print(f"{total - len(missed)}/{total} lines covered")
if missed or total == 0:
    print("Uncovered:", *missed, sep="\n  ")
    sys.exit(1)
