#!/usr/bin/env bash
# Fails unless 100% line coverage over the library sources in src/ (excl. main.cpp).
set -euo pipefail
cd "$(dirname "$0")"
fail=0
for f in src/goto_svc.cpp src/register_svc.cpp src/url_creation.cpp src/json.cpp; do
  out=$(gcov -b -c -o build -n "$f" 2>/dev/null | awk -v f="'$f'" '$0 ~ "File " f {getline; print}')
  echo "$f: $out"
  case "$out" in *"executed:100.00%"*) ;; *) fail=1 ;; esac
done
# Uncovered lines per source (from .gcov files) for diagnosis.
gcov -b -c -o build src/*.cpp >/dev/null 2>&1 || true
grep -nH '#####' *.gcov 2>/dev/null | grep -v 'main.cpp' | grep -v '^[a-z_]*\.cpp\.gcov:.*/usr/' || true
rm -f *.gcov
exit $fail
