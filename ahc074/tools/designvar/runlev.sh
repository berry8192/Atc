#!/bin/bash
# 反復固定の経路で設計を作り (9 並列)、注文の列 1..16 で測る。 usage: runlev.sh <tag> <GIT> <PIT>
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar
cd $D
tag=$1; git=$2; pit=$3
for i in $(seq -f %04g 0 29); do for s in 1 2 3 4 5 6 7 8; do echo "$i $s"; done; done | xargs -P 9 -L 1 sh -c "./gen1.sh \$0 \$1 $tag AHC_DTIME=0 AHC_GIT=$git AHC_PIT=$pit AHC_PSTOP=1e9"
for i in $(seq -f %04g 0 29); do for s in 1 2 3 4 5 6 7 8; do echo "$i $s $tag 1 16"; done; done | xargs -P 9 -L 1 sh -c './ev1.sh $0 $1 $2 $3 $4'
echo done $tag >> $D/runlev.log
