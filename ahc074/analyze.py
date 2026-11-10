#!/usr/bin/env python3
"""作戦ごとのスコア比較ツール (絶対スコアは小さいほど良い問題用)

test_results/<name>_<YYYYmmddHHMMSS>/scores.txt  (各行: seed score time [E=.. T=..]) を読む。

使い方:
  python3 analyze.py                     # 各作戦の最新 run を一覧比較
  python3 analyze.py 01_single_cell 02_x # 指定した作戦(名前 or run ディレクトリ名)だけ比較
  python3 analyze.py --all-runs          # 同じ作戦の過去 run も全部並べる
  python3 analyze.py --diff A B          # A と B の seed ごと比較 (A 視点で負けた seed を列挙)
  python3 analyze.py --feat [names...]   # 入力特徴量とスコア(ベスト比)の相関
  python3 analyze.py --html              # test_results/report.html を生成 (ブラウザで開く)

指標:
  avg     : 共通 seed での平均絶対スコア
  rank    : 疑似順位スコア。選んだ run 同士で seed ごとに本番と同じ式 1 - (n_lose + 0.5 n_tie) / n
            を計算して平均 (×100)。本番の相対評価に近い
  rel     : mean(best_i / score_i) ×100。best は test_results/best.txt (過去全 run の最良)
  E>0     : 誤りのあった seed 数 / 合計 E
"""
import argparse
import datetime
import json
import math
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.abspath(__file__))
RES = os.path.join(ROOT, "test_results")
IN_DIR = os.path.join(ROOT, "external_tools", "in")
RUN_RE = re.compile(r"^(.*)_(\d{14})$")
TL = 2.0  # 秒 (問題ごとに変更)


def p95(xs):
    xs = sorted(xs)
    return xs[min(len(xs) - 1, int(math.ceil(0.95 * len(xs))) - 1)] if xs else 0.0


def load_runs():
    runs = {}  # run_dir -> dict
    if not os.path.isdir(RES):
        return runs
    for d in sorted(os.listdir(RES)):
        m = RUN_RE.match(d)
        f = os.path.join(RES, d, "scores.txt")
        if not m or not os.path.isfile(f):
            continue
        seeds = {}
        for line in open(f):
            p = line.split()
            if len(p) < 3:
                continue
            e = t = None
            for tok in p[3:]:
                if tok.startswith("E="):
                    e = int(tok[2:])
                elif tok.startswith("T="):
                    t = int(tok[2:])
            seeds[int(p[0])] = dict(score=int(p[1]), time=float(p[2]), E=e, T=t)
        meta = {}
        mf = os.path.join(RES, d, "meta.txt")
        if os.path.isfile(mf):
            for line in open(mf, encoding="utf-8"):
                k, _, v = line.partition(":")
                meta[k.strip()] = v.strip()
        if seeds:
            runs[d] = dict(name=m.group(1), stamp=m.group(2), seeds=seeds, meta=meta)
    return runs


def load_best():
    best = {}
    f = os.path.join(RES, "best.txt")
    if os.path.isfile(f):
        for line in open(f):
            p = line.split()
            if len(p) >= 2 and int(p[1]) > 0:
                best[int(p[0])] = int(p[1])
    return best


VAL_START = 1000  # seed >= これは validation 集合


def in_set(r, which):
    ss = r["seeds"].keys()
    return all(x >= VAL_START for x in ss) if which == "val" else all(x < VAL_START for x in ss)


def latest_per_name(runs, which):
    """作戦ごとに、指定集合 (dev/val) の run のうち seed 数が十分 (>= min(100, 最大)) な最新のもの"""
    by = defaultdict(list)
    for d, r in runs.items():
        if in_set(r, which):
            by[r["name"]].append(d)
    out = []
    for name, ds in by.items():
        mx = max(len(runs[d]["seeds"]) for d in ds)
        ok = [d for d in ds if len(runs[d]["seeds"]) >= min(100, mx)]
        out.append(max(ok, key=lambda d: runs[d]["stamp"]))
    return sorted(out, key=lambda d: runs[d]["stamp"])


def select(runs, keys, all_runs, which="dev"):
    if keys:
        sel = []
        for k in keys:
            if k in runs:
                sel.append(k)
                continue
            cand = [d for d, r in runs.items() if r["name"] == k]
            if not cand:
                sys.exit("not found: %s" % k)
            if not all_runs:
                inset = [d for d in cand if in_set(runs[d], which)] or cand
                lp = [d for d in latest_per_name({d: runs[d] for d in inset}, which)]
                cand = lp or [max(inset, key=lambda d: runs[d]["stamp"])]
            sel += cand
        return sel
    if all_runs:
        return sorted(runs, key=lambda d: runs[d]["stamp"])
    return latest_per_name(runs, which)


def valid(r, s):
    v = r["seeds"].get(s)
    return v is not None and v["score"] > 0


def table(runs, sel, best):
    common = set.intersection(*[set(runs[d]["seeds"]) for d in sel])
    common = sorted(common)
    n = len(sel)
    rank = defaultdict(float)
    for s in common:
        # 失敗(score 0)は最下位扱い
        sc = [runs[d]["seeds"][s]["score"] if valid(runs[d], s) else math.inf for d in sel]
        for i, d in enumerate(sel):
            lose = sum(1 for x in sc if x < sc[i])
            tie = sum(1 for x in sc if x == sc[i]) - 1
            rank[d] += 1 - (lose + 0.5 * tie) / n
    print("common seeds: %d   runs: %d" % (len(common), n))
    hdr = "%-34s %10s %7s %7s %9s %6s %6s %5s %5s  %s" % (
        "run", "avg", "rank", "rel", "E>0", "p95T", "maxT", ">90%", "fail", "comment")
    print(hdr)
    print("-" * len(hdr))
    for d in sel:
        r = runs[d]
        vals = [r["seeds"][s] for s in common]
        ok = [v for v in vals if v["score"] > 0]
        avg = sum(v["score"] for v in ok) / max(1, len(ok))
        rels = [best[s] / r["seeds"][s]["score"] for s in common if valid(r, s) and s in best]
        rel = 100 * sum(rels) / len(rels) if rels else float("nan")
        es = [v["E"] for v in vals if v["E"]]
        ts = [v["time"] for v in vals]
        maxt = max(ts) if ts else 0
        slow = sum(1 for t in ts if t > 0.9 * TL)
        fail = len(vals) - len(ok)
        print("%-34s %10.1f %7.2f %7.2f %4d/%-4d %6.2f %6.2f %5d %5d  %s" % (
            d[:34], avg, 100 * rank[d] / max(1, len(common)), rel, len(es), sum(es), p95(ts), maxt, slow, fail,
            r["meta"].get("comment", "")))


def diff(runs, a, b):
    ra, rb = runs[a], runs[b]
    common = sorted(s for s in set(ra["seeds"]) & set(rb["seeds"]) if valid(ra, s) and valid(rb, s))
    if not common:
        sys.exit("no common valid seeds")
    rows = []
    for s in common:
        x, y = ra["seeds"][s]["score"], rb["seeds"][s]["score"]
        rows.append((math.log(x / y), s, x, y))
    win = sum(1 for r in rows if r[0] < 0)
    lose = sum(1 for r in rows if r[0] > 0)
    mean = sum(r[0] for r in rows) / len(rows)
    sd = math.sqrt(sum((r[0] - mean) ** 2 for r in rows) / max(1, len(rows) - 1))
    se = sd / math.sqrt(len(rows))
    print("A = %s\nB = %s" % (a, b))
    print("seeds %d: A win %d / lose %d / tie %d" % (len(rows), win, lose, len(rows) - win - lose))
    print("mean log(A/B) = %+.4f  (±%.4f, 2SE)  → A は B の %.2f%% のスコア" % (mean, 2 * se, 100 * math.exp(mean)))
    # 符号検定 (両側, 引き分け除外, 二項分布の正確計算)
    k, m = min(win, lose), win + lose
    pval = min(1.0, 2 * sum(math.comb(m, i) for i in range(k + 1)) / 2 ** m) if m else 1.0
    if mean + 2 * se < 0 and win > lose:
        verdict = "採用 (A が有意に良い)"
    elif mean - 2 * se > 0 and lose > win:
        verdict = "棄却 (A が有意に悪い)"
    else:
        verdict = "保留"
        if mean != 0 and se > 0:
            need = int(math.ceil(len(rows) * (2 * se / abs(mean)) ** 2))
            verdict += " (この差を 2SE で検出するには約 %d seed 必要)" % need
        elif mean == 0:
            verdict += " (差なし)"
    print("符号検定 p = %.4f   勝率 %.1f%%   → 判定: %s" % (pval, 100 * win / max(1, m), verdict))
    print("\nA が大きく負けた seed (log(A/B) 大きい順):")
    for r in sorted(rows, reverse=True)[:10]:
        if r[0] <= 0:
            break
        print("  seed %4d: A %8d  B %8d  (%+.2f%%)" % (r[1], r[2], r[3], 100 * (r[2] / r[3] - 1)))
    print("\nA が大きく勝った seed:")
    for r in sorted(rows)[:10]:
        if r[0] >= 0:
            break
        print("  seed %4d: A %8d  B %8d  (%+.2f%%)" % (r[1], r[2], r[3], 100 * (r[2] / r[3] - 1)))


# ---- 入力特徴量 (問題ごとに書き換える) ----
def features(seed):
    path = os.path.join(IN_DIR, "%04d.txt" % seed)
    if not os.path.isfile(path):
        return None
    with open(path) as f:
        N, K, P, R = map(int, f.readline().split())
        A = [int(f.readline().strip(), 2) for _ in range(P)]
    nn = []
    for i in range(P):
        nn.append(min(bin(A[i] ^ A[j]).count("1") for j in range(P) if j != i))
    return {
        "nn_ham_mean": sum(nn) / P,   # 最近傍バーコードとのハミング距離の平均
        "nn_ham_min": min(nn),
    }


def spearman(xs, ys):
    def rk(v):
        o = sorted(range(len(v)), key=lambda i: v[i])
        r = [0.0] * len(v)
        i = 0
        while i < len(o):
            j = i
            while j + 1 < len(o) and v[o[j + 1]] == v[o[i]]:
                j += 1
            for k in range(i, j + 1):
                r[o[k]] = (i + j) / 2
            i = j + 1
        return r
    a, b = rk(xs), rk(ys)
    ma, mb = sum(a) / len(a), sum(b) / len(b)
    num = sum((x - ma) * (y - mb) for x, y in zip(a, b))
    den = math.sqrt(sum((x - ma) ** 2 for x in a) * sum((y - mb) ** 2 for y in b))
    return num / den if den else float("nan")


def feat(runs, sel, best):
    cache = {}
    for d in sel:
        r = runs[d]
        seeds = [s for s in sorted(r["seeds"]) if valid(r, s) and s in best]
        rows = []
        for s in seeds:
            if s not in cache:
                cache[s] = features(s)
            if cache[s]:
                rows.append((cache[s], r["seeds"][s]["score"] / best[s]))
        if not rows:
            continue
        print("%s  (score/best と特徴量の Spearman 相関, n=%d)" % (d, len(rows)))
        for k in rows[0][0]:
            print("  %-16s %+.3f" % (k, spearman([x[0][k] for x in rows], [x[1] for x in rows])))


def load_features(seeds):
    """features() の結果を test_results/features.json にキャッシュ (入力ファイルの mtime で無効化)"""
    cf = os.path.join(RES, "features.json")
    try:
        cache = json.load(open(cf))
    except (OSError, ValueError):
        cache = {}
    out, dirty = {}, False
    for s in seeds:
        path = os.path.join(IN_DIR, "%04d.txt" % s)
        if not os.path.isfile(path):
            continue
        mt = os.path.getmtime(path)
        c = cache.get(str(s))
        if not c or c["mtime"] != mt:
            c = {"mtime": mt, "f": features(s)}
            cache[str(s)] = c
            dirty = True
        if c["f"]:
            out[s] = c["f"]
    if dirty:
        json.dump(cache, open(cf, "w"))
    return out


TREE_RE = re.compile(r"^(\s*)- (\S+) \[(\w+)\] (.*)$")


def load_tree():
    """TREE.md のツリー節を [{id, depth, status, title, files, note}] に"""
    f = os.path.join(ROOT, "TREE.md")
    if not os.path.isfile(f):
        return []
    nodes, on = [], False
    for line in open(f, encoding="utf-8"):
        if line.startswith("## "):
            on = line.strip() == "## ツリー"
            continue
        m = TREE_RE.match(line.rstrip("\n"))
        if not on or not m:
            continue
        parts = [x.strip() for x in m.group(4).split("::")]
        nodes.append({
            "id": m.group(2), "depth": len(m.group(1)) // 2, "status": m.group(3),
            "title": parts[0],
            "files": [x.strip() for x in parts[1].split(",") if x.strip()] if len(parts) > 1 else [],
            "note": parts[2] if len(parts) > 2 else "",
        })
    return nodes


def html(runs, best, latest):
    data = {
        "generated": datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S"),
        "runs": [
            {"id": d, "name": r["name"], "stamp": r["stamp"], "comment": r["meta"].get("comment", ""),
             "seeds": {s: [v["score"], v["time"], v["E"], v["T"]] for s, v in r["seeds"].items()}}
            for d, r in sorted(runs.items(), key=lambda x: x[1]["stamp"])
        ],
        "best": best,
        "latest": latest,
        "tl": TL,
        "tree": load_tree(),
        "features": load_features(sorted({s for r in runs.values() for s in r["seeds"]})),
    }
    tpl = open(os.path.join(ROOT, "report_template.html"), encoding="utf-8").read()
    js = json.dumps(data, separators=(",", ":")).replace("</", "<\\/")
    out = os.path.join(RES, "report.html")
    with open(out, "w", encoding="utf-8") as f:
        f.write(tpl.replace("/*__DATA__*/null", js))
    print("wrote", out)
    print("open: explorer.exe \"$(wslpath -w %s)\"" % out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("runs", nargs="*")
    ap.add_argument("--all-runs", action="store_true")
    ap.add_argument("--diff", nargs=2, metavar=("A", "B"))
    ap.add_argument("--feat", action="store_true")
    ap.add_argument("--html", action="store_true")
    ap.add_argument("--val", action="store_true", help="validation 集合 (seed>=1000) の run を選ぶ")
    args = ap.parse_args()
    runs = load_runs()
    if not runs:
        sys.exit("no runs in %s" % RES)
    best = load_best()
    which = "val" if args.val else "dev"
    if args.html:
        html(runs, best, select(runs, [], False, "dev"))
        return
    if args.diff:
        a, b = select(runs, args.diff, False, which)
        diff(runs, a, b)
        return
    sel = select(runs, args.runs, args.all_runs, which)
    if args.feat:
        feat(runs, sel, best)
        return
    table(runs, sel, best)


if __name__ == "__main__":
    main()
