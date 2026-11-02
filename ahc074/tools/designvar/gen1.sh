#!/bin/bash
# usage: gen1.sh <input id 4桁> <saseed> <tag>   設計を作って dc/<tag>_s<seed>/ に保存、stderr を log/gen_<tag>_<id>_<seed>.err
D=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar
i=$1; s=$2; tag=$3; shift 3
mkdir -p $D/dc/${tag}_s$s
env "$@" AHC_LOCAL=1 AHC_SASEED=$s AHC_DCACHE=$D/dc/${tag}_s$s $D/yk < /home/berry/Atc/ahc074/in_big/in/$i.txt 2> $D/log/gen_${tag}_${i}_$s.err > /dev/null
