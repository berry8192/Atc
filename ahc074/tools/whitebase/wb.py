# 白い下地 + 黒だけの紙の方式の勘定（2026-11-08）
import sys
from math import comb
def load(seed):
    L = open(f'/home/berry/Atc/ahc074/in_big/in/{seed:04d}.txt').read().split()
    return [int(s[::-1], 2) for s in L[4:4+256]]
pc = lambda x: bin(x).count('1')
# (1) s ビットの黒い紙が、でたらめな目標の黒の中に収まる確率 p_s と、必要な紙の枚数
print('(1) 黒い紙の大きさ s ごと: 目標 1 つに要る紙 32/s 枚、紙が収まる目標の割合 p_s、全目標をちょうど覆うのに要る紙の枚数')
for s in [1, 2, 3, 4, 5, 6, 7, 8, 10, 16, 32]:
    p = comb(64 - s, 32 - s) / comb(64, 32)
    need = 32 / (s * p) if s < 32 else 256
    print(f'  s={s:2d}  1注文の紙 {32/s:5.1f} 枚  出す+戻す {2*32/s:5.1f} 手  p_s={p:.5f}  要る紙 {need:10.0f} 枚')
# (2) 2 つの目標で共有できるビット: 上書き（白黒どちらでも一致）と、黒の重なり（白い下地）
agree_r = []; agree_b = []; ones_r = []; ones_b = []
for seed in range(9):
    T = load(seed)
    for a in range(256):
        ag = [64 - pc(T[a] ^ T[b]) for b in range(256) if b != a]
        on = [pc(T[a] & T[b]) for b in range(256) if b != a]
        agree_r.append(sum(ag) / len(ag)); agree_b.append(max(ag))
        ones_r.append(sum(on) / len(on)); ones_b.append(max(on))
m = lambda v: sum(v) / len(v)
print('(2) 2 目標で共有できるビット（1 目標あたり平均）')
print(f'  上書き（白でも黒でも同じ色のビット）: でたらめな相手 {m(agree_r):.1f}、いちばん近い相手 {m(agree_b):.1f}')
print(f'  白い下地（どちらも黒のビット）      : でたらめな相手 {m(ones_r):.1f}、いちばん近い相手 {m(ones_b):.1f}')
# (3) 盤面を b ビットずつに分けて、各区切りの模様ごとに専用の黒い紙を持つ場合
print('(3) 盤面を分けて、区切りの模様ごとに専用の黒い紙（1 注文の紙 = 区切りの数）')
for b in [2, 4, 8, 16, 32, 64]:
    B = 64 // b
    tot = []; ch = []
    for seed in range(9):
        T = load(seed)
        need = 0; chg = 0
        for k in range(B):
            mask = ((1 << b) - 1) << (k * b)
            pats = [t & mask for t in T]
            need += len({x for x in pats if x})  # 全部白の模様は紙なし
            # 次の注文で模様が変わる確率（直前と違う目標をでたらめに）
            same = sum(1 for i in range(256) for j in range(256) if i != j and pats[i] == pats[j])
            chg += 1 - same / (256 * 255)
        tot.append(need); ch.append(chg)
    print(f'  b={b:2d}  区切り {B:2d}  要る紙 {m(tot):6.0f} 枚  模様が変わる区切り {m(ch):5.2f}/注文  出す+戻すだけで {2*m(ch):5.1f} 手')
