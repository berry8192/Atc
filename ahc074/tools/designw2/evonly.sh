#!/bin/bash
# 保存済みの設計を計画だけで測る: evonly.sh <design tag> <eval tag> <s1> <s2> <o1> <o2> [ENV=..]  (入力 0000..0029、PAR 並列)
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2
cd $W
dt=$1; et=$2; s1=$3; s2=$4; o1=$5; o2=$6; shift 6
NI=${NI:-29}
for i in $(seq -f %04g 0 $NI); do for s in $(seq $s1 $s2); do echo "$i $s"; done; done | xargs -P ${PAR:-9} -L 1 sh -c "./ev.sh $dt $et \$0 \$1 $o1 $o2 $*"
echo "$(date +%H:%M) evonly $dt -> $et $s1-$s2 o$o1-$o2 PB=${PB:-yo} $*" >> $W/lev.log
