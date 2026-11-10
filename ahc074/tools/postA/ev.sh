#!/bin/bash
# 実験 A の手早い比べ: ev.sh <バイナリ> <seed 数> [環境変数...]  → 1 注文あたりの平均手数・誤り・内訳の平均
cd "$(dirname "$0")/../.."
B=$1; NS=$2; shift 2
OUT=$(mktemp -d /tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/evA.XXXX)
seq 0 $((NS - 1)) | xargs -P 5 -I{} bash -c 'id=$(printf "%04d" {}); env A_DBG=1 '"$*"' ./external_tools/target/release/tester '"$B"' < external_tools/in/$id.txt > /dev/null 2> '"$OUT"'/$id.err'
cat $OUT/*.err | awk '
/^ops\/order/ { n++; ops += $2; err += $4; if ($6 > mt) mt = $6 }
/^breakdown/ { for (i = 1; i <= NF; i++) { if ($i == "return") r += $(i+1); if ($i == "comp") c += $(i+1); if ($i == "dig") d += $(i+1); if ($i == "fix") f += $(i+1); if ($i == "bits") b += $(i+1) } }
/^Score = 0/ { z++ }
END { printf "n=%d  ops/order %.3f  errors %d  zero %d  maxT %.2f | return %.2f comp %.2f dig %.2f fix %.2f bad %.2f\n", n, ops/n, err, z, mt, r/n, c/n, d/n, f/n, b/n }'
rm -rf $OUT
