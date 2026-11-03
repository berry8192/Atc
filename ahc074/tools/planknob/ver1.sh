#!/bin/bash
# 誤りの検査 1 ケース (tester なし): ver1.sh <bin> <outdir> <seed>
bin=$1; out=$2; i=$(printf "%04d" $3)
s=$(date +%s.%N)
AHC_LOCAL=1 AHC_VERIFY=1 $bin < /home/berry/Atc/ahc074/in_big/in/$i.txt > /dev/null 2> $out/$i.err
e=$(date +%s.%N)
echo "WALL $(echo "$e - $s" | bc)" >> $out/$i.err
