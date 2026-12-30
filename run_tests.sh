#!/bin/bash
set -e
cd "$(dirname "$0")"
python3 verify.py
gcc -O2 -o /tmp/verify2_536 verify2.c
for f in witnesses/wit*.txt; do /tmp/verify2_536 "$f"; done
sha256sum -c SHA256SUMS
echo "run_tests PASS"
