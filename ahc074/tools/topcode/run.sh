#!/bin/bash
# 上位のコードを手元で同じ入力に走らせて、1 注文あたりの手数と誤りを並べる（AtCoder には何も送らない）
# 使い方: bash tools/topcode/run.sh <bin...>   環境変数 N=100（seed 数）PAR=10 IN=external_tools/in OUT=others/top10/runs
cd "$(dirname "$0")/../.."
N=${N:-100}; PAR=${PAR:-10}; IN=${IN:-external_tools/in}; OUT=${OUT:-others/top10/runs}
TESTER=external_tools/target/release/tester
mkdir -p "$OUT"
for B in "$@"; do
  name=$(basename "$B"); d="$OUT/$name"; mkdir -p "$d"
  seq 0 $((N - 1)) | xargs -P "$PAR" -I{} bash -c '
    id=$(printf "%04d" {}); s=$(date +%s.%N)
    timeout -k 1 10 '"$TESTER"' '"$B"' < '"$IN"'/$id.txt > '"$d"'/$id.out 2> '"$d"'/$id.err
    e=$(date +%s.%N)
    sc=$(grep -oE "Score = [0-9]+" '"$d"'/$id.err | tail -1 | awk "{print \$3}")
    et=$(grep -oE "E=[0-9]+ T=[0-9]+" '"$d"'/$id.err | tail -1)
    printf "%d %s %.2f %s\n" {} "${sc:-0}" "$(echo "$e - $s" | bc)" "$et"' | sort -n > "$d/scores.txt"
  awk -v n="$name" '{ s += $2; if ($2 == 0) f++; if ($3 > mt) mt = $3; split($4, a, "="); if (a[2] + 0 > 0) ne++ }
    END { printf "%-28s %3d ケース  1 注文あたり %.3f 手  誤りのあるケース %d  失敗 %d  最長 %.2fs\n", n, NR, s / NR / 1024, ne, f, mt }' "$d/scores.txt"
done
