#!/bin/bash
# usage: run.sh <dend> <tag> <seed4>
S=${WARM_DIR:-$(dirname $0)}  # 設計と結果の置き場
IN=/home/berry/Atc/ahc074/in_big/in/$3.txt
mkdir -p $S/dc_$2_$3
AHC_LOCAL=1 AHC_DEND=$1 AHC_PLANTL=1e4 AHC_TL=1e5 AHC_DCACHE=$S/dc_$2_$3/ ${YP:-$S/yp} < $IN > /dev/null 2> $S/st_$2_$3.txt
echo "$3 $(grep -o 'T=[0-9]*' $S/st_$2_$3.txt | tail -1) $(grep -o 'E=[0-9]*' $S/st_$2_$3.txt | tail -1)" > $S/res_$2_$3.txt
