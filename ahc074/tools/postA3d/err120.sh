#!/bin/bash
# in_big 0〜(N-1) で誤りの数を数える（並列 3 本）: err120.sh <バイナリ> [環境変数...]
cd "$(dirname "$0")/../.."
B=$1; shift
NS=${NS:-120}
D=$(mktemp -d /tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/err.XXXX)
seq ${S0:-0} $((${S0:-0} + NS - 1)) | xargs -P 3 -I{} bash -c 'id=$(printf "%04d" {}); env A_DBG=1 '"$*"' timeout 10 ./external_tools/target/release/tester '"$B"' < in_big/in/$id.txt > /dev/null 2> '"$D"'/$id.err'
grep -h "^ops/order" $D/*.err | awk -v cfg="$*" '{n++; s+=$2; e+=$4; if ($4>0) ne++; if ($6>mt) mt=$6} END {printf "%-40s n=%d ops %.4f errors %d (cases %d) eff %.4f maxT %.2f\n", cfg, n, s/n, e, ne, s/n + e*384/(n*1024), mt}'
z=$(grep -l "Score = 0" $D/*.err | wc -l); [ "$z" -gt 0 ] && echo "zero-score cases: $z"
rm -rf $D
