#!/bin/bash
# 第 6 段（区画のやり直し）: 同じ seed で案を続けて走らせ（負荷をそろえる）、手数の差と誤りを数える
# 使い方: ev.sh <名前> <seed の始め> <数> <並列> "<バイナリ> <環境変数...>" ...
#   例: ev.sh f40 0 60 5 "bin/12_cmp_c_r3" "bin/12_cmp_s" "bin/12_cmp_s A_F=40"
#   IN=in_big/in で入力を変える
cd /home/berry/Atc/ahc074
name=$1; s0=$2; n=$3; par=$4; shift 4
IN=${IN:-external_tools/in}
out=others/post/A6q/$name; mkdir -p $out
nv=$#
i=0; for v in "$@"; do echo "$v" > $out/v$i.txt; mkdir -p $out/v$i; i=$((i+1)); done
export out nv IN
seq $s0 $((s0 + n - 1)) | xargs -P $par -I{} bash -c '
  id=$(printf "%04d" {}); line="{}"
  for i in $(seq 0 $((nv-1))); do
    set -- $(cat $out/v$i.txt); b=$1; shift
    st=$(date +%s.%N)
    env "$@" ./external_tools/target/release/tester ./$b < $IN/$id.txt > $out/v$i/$id.out 2> $out/v$i/$id.err
    en=$(date +%s.%N)
    sc=$(grep -oE "Score = [0-9]+" $out/v$i/$id.err | tail -1 | awk "{print \$3}")
    line="$line ${sc:-0} $(echo "$en - $st" | bc)"
  done
  echo $line' | sort -n > $out/scores.txt
python3 -I - $out "$@" <<'PY'
import sys, statistics as st, os
out = sys.argv[1]; names = sys.argv[2:]
rows = [list(map(float, l.split())) for l in open(os.path.join(out, "scores.txt"))]
nv = len(names)
for i, nm in enumerate(names):
    sc = [r[1 + 2 * i] for r in rows]; tm = [r[2 + 2 * i] for r in rows]
    z = sum(1 for x in sc if x == 0)
    m = st.mean(sc) / 1024
    line = "v%d %-40s %.4f 手  点0 %d  最長 %.2fs" % (i, nm[:40], m, z, max(tm))
    if i > 0:
        d = [(r[1 + 2 * i] - r[1]) / 1024 for r in rows]
        line += "  差 %+.4f ±%.4f" % (st.mean(d), st.stdev(d) / len(d) ** 0.5 if len(d) > 1 else 0)
    print(line)
PY
for i in $(seq 0 $((nv-1))); do echo -n "v$i "; python3 -I tools/topcode/errcount.py $out/v$i --seeds 2000 --in $IN | sed 's/^[^ ]* *//'; done
