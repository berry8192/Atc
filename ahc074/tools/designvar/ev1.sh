#!/bin/bash
# usage: ev1.sh <input id> <saseed> <tag> <o_from> <o_to>   保存した設計を注文の列 o_from..o_to で回す (反復・時間の上限なし)
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar
i=$1; s=$2; tag=$3; a=$4; b=$5
out=$D/ev/${tag}_${i}_${s}_${a}_${b}.txt
: > $out.tmp
for o in $(seq $a $b); do
  echo "O $o" >> $out.tmp
  AHC_LOCAL=1 AHC_DCACHE=$D/dc/${tag}_s$s AHC_ORDSEED=$o AHC_PLANTL=99 AHC_TL=99 $D/yk < /home/berry/Atc/ahc074/in_big/in/$i.txt 2>&1 >/dev/null | grep -E "^(07b:|08s:|stencilMoves|E=)" >> $out.tmp
done
mv $out.tmp $out
