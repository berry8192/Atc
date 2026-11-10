#!/bin/bash
# 反復固定の経路で設計を作り (9 並列)、注文の列 o1..o2 で測る。
# usage: lev.sh <bin> <tag> <s1> <s2> <o1> <o2> <GIT> <PIT> [ENV=..]   (入力は in_big 0000..0029)
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2
cd $W
bin=$1; tag=$2; s1=$3; s2=$4; o1=$5; o2=$6; git=$7; pit=$8; shift 8
NI=${NI:-29}
for i in $(seq -f %04g 0 $NI); do for s in $(seq $s1 $s2); do echo "$i $s"; done; done | xargs -P ${PAR:-9} -L 1 sh -c "./gen.sh $bin \$0 \$1 $tag AHC_DTIME=0 AHC_GIT=$git AHC_PIT=$pit AHC_PSTOP=1e9 $*"
for i in $(seq -f %04g 0 $NI); do for s in $(seq $s1 $s2); do echo "$i $s"; done; done | xargs -P ${PAR:-9} -L 1 sh -c "./ev.sh $tag $tag \$0 \$1 $o1 $o2"
echo "$(date +%H:%M) done $tag $s1-$s2 o$o1-$o2 $bin $git $pit $*" >> $W/lev.log
