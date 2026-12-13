#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
g++ -fopenmp task4.cpp -o task4
mkdir -p results
for trial in {1..10}; do ./task4; done > results/new_runs.txt
printf 'p,critical_result,critical_time,reduction_result,reduction_time
' > results/new_benchmark.csv
awk 'NF == 7 && $1 ~ /^[1-4]$/ {print $1 "," $2 "," $3 "," $5 "," $6}' results/new_runs.txt >> results/new_benchmark.csv
