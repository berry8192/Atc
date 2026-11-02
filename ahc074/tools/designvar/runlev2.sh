#!/bin/bash
# usage: runlev2.sh <bin> <tag> <GIT> <PIT> [ENV=..]
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar
cd $D
bin=$1; tag=$2; git=$3; pit=$4; shift 4
for i in $(seq -f %04g 0 29); do for s in 1 2 3 4 5 6 7 8; do echo "$i $s"; done; done | xargs -P 9 -L 1 sh -c "./gen2.sh $bin \$0 \$1 $tag AHC_DTIME=0 AHC_GIT=$git AHC_PIT=$pit AHC_PSTOP=1e9 $*"
for i in $(seq -f %04g 0 29); do for s in 1 2 3 4 5 6 7 8; do echo "$i $s $tag 1 16"; done; done | xargs -P 9 -L 1 sh -c './ev1.sh $0 $1 $2 $3 $4'
echo done $tag >> $D/runlev.log
