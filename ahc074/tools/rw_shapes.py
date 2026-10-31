#!/usr/bin/env python3
"""ランダム枝探索 第23回: 8 目標 6 枚のブロックの「形」を全部数え上げ、1 窓の厳密な値を出す。

形 = 土台 4 枚（単独でも目標）+ 上乗せ紙 2 枚 + 組み合わせの目標 4 個（上乗せ紙を土台に重ねる 2 枚の目標）。
利用は 12 回 / 8 目標 = 1.5（今と同じ）。上乗せ紙と土台の 2 部グラフ（辺 4 本、重複なし、上乗せ紙は 1 本以上）を
同型を除いて列挙する。

1 窓の値（色パターンが一様なとき）:
  - 全員を出せる色パターンの割合
  - 覆えない目標の期待数 / 目標（確定誤りなしで最小）
  - 紙ごとの使われ方（重み）の分布
書式は rw_skewdesk / rw_grp_assign と同じ（目標を ','、各目標は上から順の紙の文字）。
使い方: python3 tools/rw_shapes.py [spec ...]（引数なしなら全列挙）
"""
import itertools
import sys


def evaluate(spec):
    tok = [[ord(c) - 65 for c in t] for t in spec.split(",")]
    T = len(tok)
    M = max(max(v) for v in tok) + 1
    csrc = [-1] * M
    for t, v in enumerate(tok):
        if len(v) == 1:
            csrc[v[0]] = t
    for t, v in enumerate(tok):
        if len(v) >= 2 and csrc[v[0]] < 0:
            csrc[v[0]] = t
    wgt = [0] * M
    for v in tok:
        for x in v:
            wgt[x] += 1
    full = 0
    unc_sum = 0
    for pat in range(1 << T):
        best = None
        for m in range(1 << M):
            u = 0
            ok = True
            for t, v in enumerate(tok):
                vis = next((x for x in v if m >> x & 1), -1)
                if vis < 0:
                    u += 1
                elif (pat >> csrc[vis] & 1) != (pat >> t & 1):
                    ok = False
                    break
            if ok and (best is None or u < best):
                best = u
        unc_sum += best
        full += best == 0
    return full / (1 << T), unc_sum / (1 << T) / T, sorted(wgt, reverse=True)


def enumerate_shapes():
    bases = "ABCF"
    patches = "DE"
    seen = set()
    out = []
    edges_all = [(p, b) for p in patches for b in bases]
    for edges in itertools.combinations(edges_all, 4):
        if any(sum(1 for e in edges if e[0] == p) == 0 for p in patches):
            continue
        # 同型判定: 土台と上乗せ紙の名前の付け替えで最小の表現
        key = None
        for pb in itertools.permutations(bases):
            for pp in itertools.permutations(patches):
                mb = dict(zip(bases, pb))
                mp = dict(zip(patches, pp))
                k = tuple(sorted((mp[p], mb[b]) for p, b in edges))
                if key is None or k < key:
                    key = k
        if key in seen:
            continue
        seen.add(key)
        spec = ",".join(list(bases) + [p + b for p, b in sorted(edges)])
        out.append(spec)
    return out


def main():
    specs = sys.argv[1:] or enumerate_shapes()
    for s in specs:
        f, u, w = evaluate(s)
        print(f"{s:28s} full={f:.4f} unc/target-window={u:.4f} weights={w}")


if __name__ == "__main__":
    main()
