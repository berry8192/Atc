#!/usr/bin/env python3
"""出力（紙の模様 + 注文ごとの手）だけから、作りによらない内訳を数える。コードは読まない。

  python3 -I tools/topcode/opstat.py <runs/名前 のフォルダ>... [--seeds 20] [--in external_tools/in]
数えるもの（1 注文あたり）:
  手 / 動かした紙の枚数 / 1 枚あたりの手 / 上へ出す手（d=0）/ 下へ入れる手（d>0）
  取り出す紙の重ねの位置（0 = 一番上）/ 入れる深さ d
  紙の模様: 1 枚が色を持つビットの数、1 ビットを色で覆う紙の数
"""
import argparse
import os
import statistics as st


def load(run, inp, sd):
    I = open(os.path.join(inp, "%04d.txt" % sd)).read().split()
    N, K, P, R = map(int, I[:4])
    orders = list(map(int, I[4 + P: 4 + P + R]))
    L = open(os.path.join(run, "%04d.out" % sd)).read().split("\n")
    pats = L[:K]
    toks = " ".join(L[K:]).split()
    ops, i = [], 0
    for _ in range(R):
        m = int(toks[i]); i += 1
        ops.append([(int(toks[i + 2 * j]), int(toks[i + 2 * j + 1])) for j in range(m)])
        i += 2 * m
    return N, K, pats, orders, ops


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("runs", nargs="+")
    ap.add_argument("--seeds", type=int, default=20)
    ap.add_argument("--in", dest="inp", default="external_tools/in")
    a = ap.parse_args()
    hdr = "%-26s %6s %6s %6s %6s %6s %7s %6s | %6s %6s %6s %6s" % (
        "名前", "手", "紙数", "手/紙", "上へ", "下へ", "取出位置", "深さd", "色ビ数", "0色紙", "覆う紙", "全色紙")
    print(hdr)
    for run in a.runs:
        S = dict(mv=[], np=[], up=[], dn=[], pos=[], dd=[], colored=[], holes0=0, cover=[], full=0)
        for sd in range(a.seeds):
            N, K, pats, orders, ops = load(run, a.inp, sd)
            mask = [sum(1 << j for j, c in enumerate(p) if c != ".") for p in pats]
            for p in pats:
                c = sum(ch != "." for ch in p)
                S["colored"].append(c)
                S["holes0"] += c == 0
                S["full"] += c == N
            for j in range(N):
                S["cover"].append(sum(p[j] != "." for p in pats))
            stack = list(range(K))
            for o in ops:
                S["mv"].append(len(o))
                S["np"].append(len(set(k for k, _ in o)))
                S["up"].append(sum(d == 0 for _, d in o))
                S["dn"].append(sum(d > 0 for _, d in o))
                for k, d in o:
                    pos = stack.index(k)
                    S["pos"].append(pos)
                    S["dd"].append(d)
                    stack.pop(pos)
                    stack.insert(d, k)
        mv = st.mean(S["mv"]); npp = st.mean(S["np"])
        print("%-26s %6.3f %6.3f %6.3f %6.3f %6.3f %7.2f %6.2f | %6.1f %6.1f %6.1f %6.1f" % (
            os.path.basename(run.rstrip("/"))[:26], mv, npp, mv / npp, st.mean(S["up"]), st.mean(S["dn"]),
            st.mean(S["pos"]), st.mean(S["dd"]), st.mean(S["colored"]), S["holes0"] / a.seeds, st.mean(S["cover"]),
            S["full"] / a.seeds))


if __name__ == "__main__":
    main()
