#!/bin/bash
# 時間で決める A/B の 1 対: ab1.sh <outdir> <binA> <binB> <seed>。偶数の seed は A が先、奇数は B が先 (公式 tester)
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/gspeed/yn
out=$1; A=$2; B=$3; i=$4
id=$(printf "%04d" $i)
T=/home/berry/Atc/ahc074/external_tools/target/release/tester
run() { local tag=$1 bin=$2; s=$(date +%s.%N); timeout -k 1 10 $T $bin < /home/berry/Atc/ahc074/in_big/in/$id.txt > /dev/null 2> $out/${tag}_$id.err; e=$(date +%s.%N); echo "WALL $(echo "$e - $s" | bc)" >> $out/${tag}_$id.err; }
if [ $((i % 2)) -eq 0 ]; then run A $A; run B $B; else run B $B; run A $A; fi
