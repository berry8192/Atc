#!/bin/bash
# usage: gen2.sh <bin> <input id> <saseed> <tag> [ENV=..]  任意の版で設計を作って dc/<tag>_s<seed>/ に保存
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar
bin=$1; i=$2; s=$3; tag=$4; shift 4
mkdir -p $D/dc/${tag}_s$s
env "$@" AHC_LOCAL=1 AHC_SASEED=$s AHC_DCACHE=$D/dc/${tag}_s$s $D/$bin < /home/berry/Atc/ahc074/in_big/in/$i.txt 2> $D/log/gen_${tag}_${i}_$s.err > /dev/null
