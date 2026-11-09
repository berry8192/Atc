#!/bin/bash
# 実験 A 第 3 段（持ち越し）の比べ: 設計の時間の上限を外して（同じ入力なら同じ設計）、seed 0..N-1 を走らせる
# 使い方: N=30 PAR=3 bash tools/postA3k/cmp.sh <名前> <バイナリ> [環境変数=値 ...]
cd "$(dirname "$0")/../.."
name=$1; bin=$2; shift 2
N=${N:-30}; PAR=${PAR:-3}; START=${START:-0}
d=others/post/A3k/cmp_$name; mkdir -p $d
export A_MHARD=100 A_SHARD=100
for kv in "$@"; do export "$kv"; done
seq $START $((START + N - 1)) | xargs -P $PAR -I{} bash -c 'id=$(printf "%04d" {}); s=$(date +%s.%N); external_tools/target/release/tester '"$bin"' < external_tools/in/$id.txt > '"$d"'/$id.out 2> '"$d"'/$id.err; e=$(date +%s.%N); sc=$(grep -oE "Score = [0-9]+" '"$d"'/$id.err | tail -1 | awk "{print \$3}"); printf "%d %s %.2f\n" {} "${sc:-0}" "$(echo "$e - $s" | bc)"' | sort -n > $d/scores.txt
awk -v n=$name '{s+=$2; if($2==0)f++; if($3>m)m=$3} END {printf "%-24s %3d ケース %.4f 手 失敗 %d 最長 %.2fs\n", n, NR, s/NR/1024, f, m}' $d/scores.txt
