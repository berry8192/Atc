#!/bin/bash
# usage: ev.sh <design tag> <eval tag> <input id> <saseed> <o_from> <o_to> [ENV=..]
#   保存した設計を注文の列 o_from..o_to で回す (計画は 08yo = $W/yo、PB=<bin> で変えられる。計画の時間の上限は実質なし: PLANTL=TL=1e4)
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2
PB=${PB:-yo}
dt=$1; et=$2; i=$3; s=$4; a=$5; b=$6; shift 6
out=$W/ev/${et}_${i}_${s}_${a}_${b}.txt
: > $out.tmp
for o in $(seq $a $b); do
  echo "O $o" >> $out.tmp
  env "$@" AHC_LOCAL=1 AHC_DCACHE=$W/dc/${dt}_s$s AHC_ORDSEED=$o AHC_PLANTL=1e4 AHC_TL=1e4 $W/$PB < /home/berry/Atc/ahc074/in_big/in/$i.txt 2>&1 >/dev/null | grep -E "^(07b:|08s:|stencilMoves|E=)" >> $out.tmp
done
mv $out.tmp $out
