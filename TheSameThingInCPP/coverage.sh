#!/usr/bin/env bash
# Fails unless every non-test source file reports 100% line coverage.
set -euo pipefail
cd "$(dirname "$0")"
report=$(gcov -n -r -s . $(find build -name '*.gcda' -not -path 'build/tests/*') 2>&1)
echo "$report"
status=0
files=0
while read -r file pct; do
    case "$file" in tests/*) continue ;; esac
    files=$((files + 1))
    if [ "$pct" != "100.00%" ]; then
        echo "NOT 100%: $file ($pct)"; status=1
    fi
done < <(echo "$report" | awk -F"'" '/^File /{f=$2} /^Lines executed:/{split($2,x," "); sub("Lines executed:","",$1); split($1,b," "); print f, b[1]}')
[ "$files" -gt 0 ] || { echo "no coverage data"; exit 1; }
[ "$status" -eq 0 ] && echo "Coverage OK: 100% on $files files"
exit "$status"
