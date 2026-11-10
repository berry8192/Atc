#!/bin/bash
# usage: gen.sh <bin> <input id 4桁> <saseed> <tag> [ENV=..]  設計を作って dc/<tag>_s<seed>/ に保存、stderr を log/gen_<tag>_<id>_<seed>.err
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2
bin=$1; i=$2; s=$3; tag=$4; shift 4
mkdir -p $W/dc/${tag}_s$s
env "$@" AHC_LOCAL=1 AHC_SASEED=$s AHC_DCACHE=$W/dc/${tag}_s$s $W/$bin < /home/berry/Atc/ahc074/in_big/in/$i.txt 2> $W/log/gen_${tag}_${i}_$s.err > /dev/null
