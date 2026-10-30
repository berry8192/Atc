#!/bin/bash
# Usage: [C="コメント"] [START=0] [IN=external_tools/in] [FREEZE_BEST=1] \
#        bash test.sh <src.cc|src.py> [num_seeds=100] [parallel=10]
#   公式 tester 経由で seed START..START+num-1 を並列実行し、絶対スコア(2KE+T, 小さいほど良い)を集計。
#   - 失敗(score 0)は平均に入れず別集計。タイムアウト(TL×5)・TLE(壁時計 > TL)・TL 90% 超を警告
#   - test_results/best.txt に seed ごとの最良スコア (FREEZE_BEST=1 で更新しない)
#     ※ best は入力ファイル名(seed番号)で管理するので、IN を変えるときは seed 番号が重ならないようにする
#   - 相対指標 rel = mean(best_i / score_i) * 100  (100 が全 seed でベストタイ、今回更新前の best と比較)
#   - run ごとに OUTDIR/meta.txt（コメント・git hash・条件）とソースのコピー、test_results/index.tsv に1行追記
#   - flock で同時実行を直列化（並行実行は時間計測を歪める）

SRC=${1:?usage: bash test.sh <src.cc|src.py> [num] [par]}
NUM=${2:-100}
PAR=${3:-10}
START=${START:-0}
IN=${IN:-external_tools/in}
TL=2.0
cd "$(dirname "$0")"
NAME=$(basename "${SRC%.*}")
[ "${SRC##*.}" = py ] && NAME="${NAME}_py"
mkdir -p bin test_results

exec 9> test_results/.lock
if ! flock -n 9; then
    echo "another test.sh is running; waiting..."
    flock 9
fi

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

LAST=$((START + NUM - 1))
for i in $(seq "$START" "$LAST"); do
    [ -f "$IN/$(printf "%04d" "$i").txt" ] || { echo "missing input: $IN/$(printf "%04d" "$i").txt (gen で生成してください)"; exit 1; }
done

STAMP=$(date +%Y%m%d%H%M%S)
OUTDIR=test_results/${NAME}_$STAMP
mkdir -p "$OUTDIR"
cp "$SRC" "$OUTDIR/"
GIT=$(git rev-parse --short HEAD 2>/dev/null)
[ -n "$(git status --porcelain -- "$SRC" 2>/dev/null)" ] && GIT="$GIT-dirty"
{
    echo "comment: ${C:-}"
    echo "src: $SRC"
    echo "git: $GIT"
    echo "seeds: $START..$LAST"
    echo "in: $IN"
    echo "par: $PAR"
    echo "env: $(env | grep '^AHC_' | tr '\n' ' ')"
} > "$OUTDIR/meta.txt"

run_one() {
    i=$1
    id=$(printf "%04d" "$i")
    start=$(date +%s.%N)
    timeout -k 1 "$TIMEOUT" "$TESTER" $CMD < "$IN/$id.txt" > "$OUTDIR/$id.out" 2> "$OUTDIR/$id.err"
    rc=$?
    end=$(date +%s.%N)
    [ $rc -eq 124 ] && echo "TIMEOUT" >> "$OUTDIR/$id.err"
    score=$(grep -oE "Score = [0-9]+" "$OUTDIR/$id.err" | tail -1 | awk '{print $3}')
    [ $rc -eq 124 ] && score=0
    et=$(grep -oE "E=[0-9]+ T=[0-9]+" "$OUTDIR/$id.err" | tail -1)
    printf "%d %s %.2f %s\n" "$i" "${score:-0}" "$(echo "$end - $start" | bc)" "$et"
}
export -f run_one
export OUTDIR CMD TESTER IN
export TIMEOUT=$(echo "$TL * 5" | bc)

seq "$START" "$LAST" | xargs -P "$PAR" -I{} bash -c 'run_one {}' | sort -n > "$OUTDIR/scores.txt"

BEST=test_results/best.txt
touch "$BEST"
SUMMARY=$(awk -v best="$BEST" -v name="$NAME" -v tl="$TL" -v freeze="${FREEZE_BEST:-0}" '
BEGIN { while ((getline l < best) > 0) { split(l, f, " "); b[f[1]] = f[2]; bn[f[1]] = f[3] } }
{
    s = $2; t = $3; if (t > maxt) { maxt = t; maxts = $1 }
    if (t > tl) { tle++; tles = tles " " $1 } else if (t > tl * 0.9) warn++
    if (s == 0) { fail = fail " " $1; nf++; next }   # 失敗は平均に入れない
    n++; sum += s
    if ($1 in b) { rel += b[$1] / s; cmp++; if (s < b[$1]) win++; else if (s > b[$1]) lose++ }
    if (!($1 in b) || s < b[$1]) { nb[$1] = s; nbn[$1] = name }
}
END {
    printf "seeds: %d (valid %d, fail %d)  avg: %.1f  (per order: %.2f)\n", n + nf, n, nf, n ? sum / n : 0, n ? sum / n / 1024 : 0
    printf "max time: %.2fs (seed %d)  >90%%TL: %d  TLE(>%.1fs): %d\n", maxt, maxts, warn, tl, tle
    if (fail != "") printf "\033[31mfailed seeds:%s\033[0m\n", fail
    if (tles != "") printf "\033[31mTLE seeds:%s\033[0m\n", tles
    if (cmp > 0) printf "rel vs best: %.2f  (win %d / lose %d / %d)\n", rel / cmp * 100, win, lose, cmp
    if (freeze != "1") {
        for (k in nb) { b[k] = nb[k]; bn[k] = nbn[k] }
        for (k in b) print k, b[k], bn[k] > best
    }
    # index.tsv 用: avg rel win lose maxt tle fail
    printf "#IDX\t%.1f\t%.2f\t%d\t%d\t%.2f\t%d\t%d\n", n ? sum / n : 0, cmp ? rel / cmp * 100 : 0, win, lose, maxt, tle, nf
}' "$OUTDIR/scores.txt")
echo "$SUMMARY" | grep -v '^#IDX'
[ "${FREEZE_BEST:-0}" = 1 ] || sort -n -o "$BEST" "$BEST"
grep -h "E=[1-9]" "$OUTDIR/scores.txt" | awk '{print "\033[33mE>0: seed " $1 " " $4 "\033[0m"}'

IDX=test_results/index.tsv
[ -f "$IDX" ] || printf "run\tcomment\tseeds\tavg\trel\twin\tlose\tmaxT\ttle\tfail\tgit\n" > "$IDX"
printf "%s\t%s\t%s\t%s\t%s\n" "${NAME}_$STAMP" "${C:-}" "$START..$LAST" \
    "$(echo "$SUMMARY" | grep '^#IDX' | cut -f2-)" "$GIT" >> "$IDX"
echo "results: $OUTDIR"
