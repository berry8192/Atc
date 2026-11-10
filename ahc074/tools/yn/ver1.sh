#!/bin/bash
# 誤りの検査 1 ケース (tester なし): ver1.sh <bin> <seed>
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/gspeed/yn
bin=$1; i=$(printf "%04d" $2)
s=$(date +%s.%N)
AHC_LOCAL=1 AHC_VERIFY=1 $D/$bin < /home/berry/Atc/ahc074/in_big/in/$i.txt > /dev/null 2> $D/verify/$i.err
e=$(date +%s.%N)
echo "WALL $(echo "$e - $s" | bc)" >> $D/verify/$i.err
