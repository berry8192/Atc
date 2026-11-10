#!/bin/bash
# usage: pt1.sh <input id> <saseed> <tag> <o_from> <o_to>  目標ごとの手数を pt/<tag>_<id>_<seed>.txt に足す
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar
i=$1; s=$2; tag=$3; a=$4; b=$5
out=$D/pt/${tag}_${i}_${s}_${a}_${b}.txt
rm -f $out.tmp
for o in $(seq $a $b); do
  AHC_LOCAL=1 AHC_DCACHE=$D/dc/${tag}_s$s AHC_ORDSEED=$o AHC_PLANTL=99 AHC_TL=99 PT_OUT=$out.tmp $D/ykt < /home/berry/Atc/ahc074/in_big/in/$i.txt > /dev/null 2>&1
done
mv $out.tmp $out
