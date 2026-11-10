#!/bin/bash
# 第 4 段（範囲塗りに向く設計）用の写し。使い方: evr.sh <名前> <N> <PAR> "<環境変数 案0>" "<環境変数 案1>" ...
# 同じ seed で案を続けて走らせ（負荷をそろえる）、時間で切れる所は切らない（A_MHARD 等を大きく）。
cd /home/berry/Atc/ahc074
name=$1; n=$2; par=$3; shift 3
out=others/post/A4r/$name; mkdir -p $out
nv=$#
i=0; for v in "$@"; do echo "$v" > $out/v$i.txt; i=$((i+1)); done
export out nv BIN
seq 0 $((n-1)) | xargs -P $par -I{} bash -c '
  id=$(printf "%04d" {}); line="{}"
  for i in $(seq 0 $((nv-1))); do
    v=$(cat $out/v$i.txt)
    env A_MHARD=9 A_SHARD=9 A_PFHARD=9 A_PRWTL=100 A_CMDPTL=100 $v ./external_tools/target/release/tester ${BIN:-./bin/12_cmp_r} < external_tools/in/$id.txt > /dev/null 2> $out/$id.$i.err
    sc=$(grep -oE "Score = [0-9]+" $out/$id.$i.err | tail -1 | awk "{print \$3}")
    line="$line ${sc:-0}"
  done
  echo $line' | sort -n > $out/scores.txt
python3 - $out/scores.txt "$@" <<'PY'
import sys, statistics as st
rows = [list(map(int, l.split())) for l in open(sys.argv[1])]
vs = sys.argv[2:]
for i, v in enumerate(vs):
    xs = [r[1 + i] / 1024 for r in rows]
    bad = sum(1 for r in rows if r[1 + i] == 0)
    good = [r for r in rows if all(x > 0 for x in r[1:])]
    d = [(r[1 + i] - r[1]) / 1024 for r in good]
    print("%-50s 平均 %.4f 手  失敗 %d  案0との差 %+.4f ±%.4f" % (v[:50], st.mean([r[1 + i] / 1024 for r in good]), bad, st.mean(d), (st.stdev(d) / len(d) ** 0.5) if len(d) > 1 else 0))
PY
