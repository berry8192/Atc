#!/bin/bash
# 第 3 段・設計の手早い比べ（並列 3 本）: ev3.sh <バイナリ> <seed 数> [環境変数...]
#   START=0 で始めの seed を変えられる。出力: 1 注文あたりの手数・内訳・設計の統計の平均
cd "$(dirname "$0")/../.."
B=$1; NS=$2; shift 2
S0=${START:-0}
OUT=$(mktemp -d /tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/ev3.XXXX)
seq $S0 $((S0 + NS - 1)) | xargs -P ${PAR:-3} -I{} bash -c 'id=$(printf "%04d" {}); env A_DBG=1 '"$*"' ./external_tools/target/release/tester '"$B"' < external_tools/in/$id.txt > /dev/null 2> '"$OUT"'/$id.err'
cat $OUT/*.err | awk '
/^ops\/order/ { n++; ops += $2; err += $4; if ($6 > mt) mt = $6 }
/^breakdown/ { for (i = 1; i <= NF; i++) { if ($i == "comp") c += $(i+1); if ($i == "orders") po += $(i+1); if ($i == "dig") d += $(i+1); if ($i == "fix") f += $(i+1) } }
/^plan2/ { for (i = 1; i <= NF; i++) if ($i == "return") r += $(i+1) }
/^fixstat/ { bad += $3; wr += $5 }
/^design stats/ { tl += $6; ho += $8; hd += $15; fd += $18; rel += $20; lg += $22 }
/^Score = 0/ { z++ }
END { printf "n=%d ops %.4f err %d zero %d maxT %.2f | ret %.2f comp %.3f (%.2f/pair-order) dig %.3f fix %.3f bad %.2f wrong %.2f | tail %.2f hole %.2f hdiff %.2f fdiff %.2f rel %.2f lg %.2f\n", n, ops/n, err, z, mt, r/n, c/n, (po>0? c/po : 0), d/n, f/n, bad/n, wr/n, tl/n, ho/n, hd/n, fd/n, rel/n, lg/n }'
rm -rf $OUT
