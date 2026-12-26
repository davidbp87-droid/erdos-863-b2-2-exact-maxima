#!/bin/sh
set -e
cd "$(dirname "$0")"
sha256sum -c SHA256SUMS
nice -n 10 python3 verify_witnesses.py
gcc -O3 -o /tmp/exact863_test exact_max.c
nice -n 10 /tmp/exact863_test 30 0 0 | grep -q 'best=11'
nice -n 10 /tmp/exact863_test 35 1 0 | grep -q 'best=10'
echo "ALL PASS (full exact table: run exact_max.c per data.csv; independent brute force in verify_independent.py)"
