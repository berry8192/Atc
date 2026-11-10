#!/bin/bash
# 全部の比べを summary.txt に (反復固定は基準 b、時間で作る設計は基準 tb)
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/temp
cd $W
{
echo "== 反復固定 (b, 乱数 1-8)"; python3 py/cmp.py b gt0_2 gt0_4 gt1_035 gt1_07 gt1_1 pt0_1 pt0_25 pt1_005 pt1_02 wshp_015 wshp_05 gf045 gf065 gt0_2t gt0_4t pt0_1t wshp_015t c1 c3 c2
echo "== 反復固定 (b, 乱数 9-16)"; python3 py/cmp.py b gt1_07 wshp_015t c1 -s 9-16
echo "== 反復固定 (b, 乱数 1-16)"; python3 py/cmp.py b gt1_07 wshp_015t c1 -s 1-16
echo "== 反復固定 c1 との差"; python3 py/cmp.py c1 c3 c2
echo "== 1 反復の時間の比 (乱数 1-8)"; python3 py/tratio.py b gt0_2 gt0_4 gt1_035 gt1_07 gt1_1 pt0_1 pt0_25 pt1_005 pt1_02 wshp_015 wshp_05 gf045 gf065 gt0_2t gt0_4t pt0_1t wshp_015t c1 c3 c2
echo "== 時間で作る設計 (tb, 乱数 1-8)"; python3 py/cmp.py tb tc1 tgt0_4 tgt1_07 tc4 twshp_015 tgf065 tgf045 tpt0_1 tgt0_2
echo "== 時間で作る設計 (tb, 乱数 9-16)"; python3 py/cmp.py tb tc1 tgt0_4 tgt1_07 -s 9-16
echo "== 時間で作る設計 (tb, 乱数 17-24)"; python3 py/cmp.py tb tgt1_07 -s 17-24
echo "== 時間で作る設計 (tb, 乱数 1-16)"; python3 py/cmp.py tb tc1 tgt0_4 tgt1_07 -s 1-16
echo "== 時間で作る設計 (tb, 乱数 1-24)"; python3 py/cmp.py tb tgt1_07 -s 1-24
echo "== 時間で作る設計の反復"; python3 py/its.py tb tc1 tgt0_4 tgt1_07 tc4 twshp_015 tgf065 tgf045 tpt0_1 tgt0_2
echo "== 時間で作る設計 tb − 反復固定 b"; python3 py/cmp.py b tb -s 1-16
} > $W/summary.txt 2>&1
