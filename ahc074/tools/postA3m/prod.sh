#!/bin/bash
# 本番と同じ時間の条件で 100 ケースを 10 並列で走らせ、手数（誤りの罰込み）と時間を出す。誤りは tools/topcode/errcount.py で数える
# 使い方: IN=external_tools/in N=100 PAR=10 bash tools/postA3m/prod.sh <名前> <バイナリ> [環境変数=値 ...]
cd "$(dirname "$0")/../.."
name=$1; bin=$2; shift 2
IN=${IN:-external_tools/in}; N=${N:-100}; PAR=${PAR:-10}
out=others/post/A3m/prod_$name; mkdir -p $out
export ENVV="$*" BIN="$bin" IN out
seq 0 $((N - 1)) | xargs -P $PAR -I{} bash -c 'id=$(printf "%04d" {}); s=$(date +%s.%N); env $ENVV ./external_tools/target/release/tester $BIN < $IN/$id.txt > $out/$id.out 2> $out/$id.err; e=$(date +%s.%N); sc=$(grep -oE "Score = [0-9]+" $out/$id.err | tail -1 | awk "{print \$3}"); printf "%d %s %.2f\n" {} "${sc:-0}" "$(echo "$e - $s" | bc)"' | sort -n > $out/scores.txt
awk -v n="$name" '{ s += $2; t += $3; if ($3 > mt) mt = $3; if ($3 > 2.0) a++; if ($2 == 0) f++ } END { printf "%-22s %.3f 手  時間 平均 %.2f 最長 %.2f  2秒超 %d  点0 %d\n", n, s/NR/1024, t/NR, mt, a, f }' $out/scores.txt
