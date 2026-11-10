#!/usr/bin/env python3
"""順位表のスナップショットから、自分の位置・混み具合を読む（他人の手数は見えない前提）。
使い方: python3 tools/standings_analysis.py [スナップショット.json]
- 1ケースあたりの順位点 = そのケースで勝った人の割合（問題文: round(1e9(1 - r/n))）
- 順番がいつも同じなら、順位点 ≈ 1 - (順位 - 0.5)/n の直線に乗る。直線からのずれと、隣との間隔（1/n 単位）を出す
"""
import glob, json, sys
f = sys.argv[1] if len(sys.argv) > 1 else sorted(glob.glob('standings/ahc074_with_ai_*.json'))[-1]
sd = [r for r in json.load(open(f))['StandingsData'] if r['TotalResult']['Count'] > 0]
n = len(sd)
pc = [r['TotalResult']['Score'] / 100 / 50 / 1e9 for r in sd]
dev = [pc[i] - (1 - (i + 0.5) / n) for i in range(n)]
gaps = [(pc[i] - pc[i + 1]) * n for i in range(n - 1)]
print(f'{f}: 提出者 {n} 人')
print('直線からのずれ: 最大', round(max(abs(x) for x in dev), 4), ' 上位60人の平均の絶対値', round(sum(abs(x) for x in dev[:60]) / 60, 4))
print('隣との間隔（1/n 単位）上位60人: 0.2 未満（ほぼ同点）', sum(1 for g in gaps[:60] if g < 0.2), '組 / 平均', round(sum(gaps[:60]) / 60, 2))
for i, r in enumerate(sd):
    if r['UserScreenName'] == 'berry':
        print('自分:', i + 1, '位, 順位点', round(pc[i], 4), ' 直線とのずれ', round(dev[i], 4))
