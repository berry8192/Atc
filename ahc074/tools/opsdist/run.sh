#!/bin/bash
# 08yp の注文ごとの手数を stderr に書き出す写しを作り、100 ケースを回す（AHC_LOCAL=1、9 並列）
# 使い方: bash tools/opsdist/run.sh <作業ディレクトリ>  →  python3 tools/opsdist/anal.py <作業ディレクトリ>/r2
# 出力の行: OPS <注文の番号> <目標> <手数> <主の紙の枚数> <主の紙が色を持つビットの数>
S=$1; mkdir -p $S/r2
sed 's|^        T += ops.size();$|        T += ops.size(); if (getenv("AHC_OPSLOG")) { u64 cv = 0; for (int q : G7::mainList[a]) cv \|= supp[q]; fprintf(stderr, "OPS %d %d %d %d %d\\n", (int)r, (int)a, (int)ops.size(), (int)G7::mainList[a].size(), __builtin_popcountll(cv)); }|' 08yp_plan.cc > $S/yp_ops2.cc
g++ -O2 -std=c++17 -o $S/yp_ops2 $S/yp_ops2.cc
seq -f "%04g" 0 99 | xargs -P 9 -I{} sh -c "AHC_LOCAL=1 AHC_OPSLOG=1 $S/yp_ops2 < in_big/in/{}.txt 2> $S/r2/{}.err > /dev/null"
