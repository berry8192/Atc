#!/bin/bash
# 同一性の確かめ 1 件: ident1.sh <tag> <seed> [環境変数...]  (反復固定の経路で 08ym と 08yn の出力を比べる)
#   seed: in_big の番号 (0005 など) か e0000 (external_tools/in)。結果: <tag> <seed> SAME/DIFF と E,T
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/gspeed/yn
A=/home/berry/Atc/ahc074
tag=$1; s=$2; shift 2
case $s in e*) f=$A/external_tools/in/${s#e}.txt;; *) f=$A/in_big/in/$s.txt;; esac
o=$W/ident/${tag}_$s
env AHC_LOCAL=1 AHC_DTIME=0 AHC_GIT=2e7 AHC_PIT=4e6 AHC_PSTOP=1e9 AHC_PLANTL=99 AHC_TL=99 "$@" $W/ym < $f > $o.ym.out 2> $o.ym.err
env AHC_LOCAL=1 AHC_DTIME=0 AHC_GIT=2e7 AHC_PIT=4e6 AHC_PSTOP=1e9 AHC_PLANTL=99 AHC_TL=99 "$@" $W/yn_final < $f > $o.yn.out 2> $o.yn.err
r=DIFF; cmp -s $o.ym.out $o.yn.out && r=SAME
bad=$(grep -c "bad\|mismatch" $o.yn.err)
echo "$tag $s $r $(grep -o 'E=[0-9]* T=[0-9]*' $o.ym.err | tail -1) / $(grep -o 'E=[0-9]* T=[0-9]*' $o.yn.err | tail -1) bad=$bad"
