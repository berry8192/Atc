#!/usr/bin/env python3
"""第42〜45回: rw_r42 の arm を同じ seed で交互に回す（並列 P）。
使い方: python3 tools/rw_r42_run.py <outdir> <seeds: 0-15 か 0,3,5> <P> <arm名=ENV1=v1,ENV2=v2> [<arm名=...> ...]
  共通の環境変数は RW_COMMON="AHC_DTIME=0 AHC_GIT=..." で渡す。出力は <outdir>/v<arm>_<seed>.txt（stderr の要約行）。
集計: python3 tools/rw_ivs_ab.py <outdir> <基準の arm> <arm...>（T, E）。机上は tools/rw_r42_desk.py。"""
import os, subprocess, sys, itertools
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.environ.get("RW_BIN", os.path.join(ROOT, "bin", "rw_r42"))
out, seeds_s, P = sys.argv[1], sys.argv[2], int(sys.argv[3])
arms = []
for a in sys.argv[4:]:
    name, _, envs = a.partition("=")
    env = dict(kv.split("=", 1) for kv in envs.split(",") if kv)
    arms.append((name, env))
if "-" in seeds_s:
    lo, hi = map(int, seeds_s.split("-")); seeds = list(range(lo, hi + 1))
else:
    seeds = [int(x) for x in seeds_s.split(",")]
common = dict(kv.split("=", 1) for kv in os.environ.get("RW_COMMON", "").split() if kv)
os.makedirs(out, exist_ok=True)
jobs = [(s, a) for s in seeds for a in arms]  # seed ごとに arm を並べる（同じ時間帯に回す）


def run(job):
    s, (name, env) = job
    e = dict(os.environ); e.update({"AHC_LOCAL": "1", "AHC_SKSTAT": "1"}); e.update(common); e.update(env)
    inp = os.path.join(ROOT, "external_tools", "in", f"{s:04d}.txt")
    with open(inp) as f:
        r = subprocess.run([BIN], stdin=f, capture_output=True, text=True, env=e)
    keep = [l[:600] for l in r.stderr.splitlines() if l.startswith(("SK ", "E=", "stencilMoves", "RW "))]
    with open(os.path.join(out, f"v{name}_{s}.txt"), "w") as g:
        g.write("\n".join(keep) + "\n")


with ThreadPoolExecutor(P) as ex:
    list(ex.map(run, jobs))
