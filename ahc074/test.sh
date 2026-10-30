#!/bin/bash
# Usage: bash test.sh <src.cc|src.py> [num_seeds=100] [parallel=10]
#   公式 tester 経由で seed 0..num-1 を並列実行し、絶対スコア(2KE+T, 小さいほど良い)を集計。
#   test_results/best.txt に seed ごとの最良スコアを保持し、相対指標も出す。
#   相対指標 rel = mean(best_i / score_i) * 100  (100 が全 seed でベストタイ)
#   ※ best は今回の結果で更新する前の値と比較する

SRC=${1:?usage: bash test.sh <src.cc> [num] [par]}
NUM=${2:-100}
PAR=${3:-10}
cd "$(dirname "$0")"
NAME=$(basename "${SRC%.*}")
[ "${SRC##*.}" = py ] && NAME="${NAME}_py"
mkdir -p bin test_results
case "$SRC" in
    *.cc)
        BIN="bin/$NAME"
        if [ ! -x "$BIN" ] || [ "$SRC" -nt "$BIN" ]; then
            echo "Compiling $SRC -> $BIN"
            g++ -O2 -std=c++17 -o "$BIN" "$SRC" || exit 1
        fi
        CMD="./$BIN" ;;
    *.py) CMD="python3 $SRC" ;;
    *) echo "unsupported: $SRC"; exit 1 ;;
esac

TOOLS=external_tools
TESTER=$TOOLS/target/release/tester
[ -x "$TESTER" ] || (cd $TOOLS && cargo build -r) || exit 1

OUTDIR=test_results/${NAME}_$(date +%Y%m%d%H%M%S)
mkdir -p "$OUTDIR"

run_one() {
    i=$1
    id=$(printf "%04d" "$i")
    start=$(date +%s.%N)
    "$TESTER" $CMD < "$TOOLS/in/$id.txt" > "$OUTDIR/$id.out" 2> "$OUTDIR/$id.err"
    end=$(date +%s.%N)
    score=$(grep -oE "Score = [0-9]+" "$OUTDIR/$id.err" | awk '{print $3}')
    et=$(grep -oE "E=[0-9]+ T=[0-9]+" "$OUTDIR/$id.err" | tail -1)
    printf "%d %s %.2f %s\n" "$i" "${score:-0}" "$(echo "$end - $start" | bc)" "$et"
}
export -f run_one
export OUTDIR CMD TESTER TOOLS

seq 0 $((NUM - 1)) | xargs -P "$PAR" -I{} bash -c 'run_one {}' | sort -n > "$OUTDIR/scores.txt"

BEST=test_results/best.txt
touch "$BEST"
awk -v best="$BEST" -v name="$NAME" '
BEGIN { while ((getline l < best) > 0) { split(l, f, " "); b[f[1]] = f[2]; bn[f[1]] = f[3] } }
{
    s = $2; n++; sum += s; t = $3; if (t > maxt) { maxt = t; maxts = $1 }
    if (s == 0) { fail = fail " " $1; next }
    if ($1 in b) { rel += b[$1] / s; cmp++; if (s < b[$1]) win++; else if (s > b[$1]) lose++ }
    if (!($1 in b) || s < b[$1]) { b[$1] = s; bn[$1] = name }
}
END {
    printf "seeds: %d  avg: %.1f  (per order: %.2f)\n", n, sum / n, sum / n / 1024
    printf "max time: %.2fs (seed %d)\n", maxt, maxts
    if (fail != "") printf "\033[31mfailed seeds:%s\033[0m\n", fail
    if (cmp > 0) printf "rel vs best: %.2f  (win %d / lose %d / %d)\n", rel / cmp * 100, win, lose, cmp
    for (k in b) print k, b[k], bn[k] > best
}' "$OUTDIR/scores.txt"
sort -n -o "$BEST" "$BEST"
grep -h "E=[1-9]" "$OUTDIR/scores.txt" | awk '{print "\033[33mE>0: seed " $1 " " $4 "\033[0m"}'
echo "results: $OUTDIR"
