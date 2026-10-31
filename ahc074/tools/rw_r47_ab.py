#!/usr/bin/env python3
"""第47回: 別々のバイナリの arm を同じ seed で交互に回す（時間で決める設計の A/B 用、並列 P）。
使い方: python3 tools/rw_r47_ab.py <outdir> <seeds: 0-99 か 0-99,1000-1099> <P> <arm名=bin名:ENV1=v1,ENV2=v2> ...
  bin名は bin/ の下の名前。出力は <outdir>/v<arm>_<seed>.txt（stderr の要約行）。集計は tools/rw_ivs_ab.py か tools/rw_r42_desk.py。"""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
out, seeds_s, P = sys.argv[1], sys.argv[2], int(sys.argv[3])
arms = []
for a in sys.argv[4:]:
    name, _, rest = a.partition("=")
    b, _, envs = rest.partition(":")
    env = dict(kv.split("=", 1) for kv in envs.split(",") if kv)
    arms.append((name, os.path.join(ROOT, "bin", b), env))
seeds = []
for part in seeds_s.split(","):
    if "-" in part:
        lo, hi = map(int, part.split("-")); seeds += list(range(lo, hi + 1))
    else:
        seeds.append(int(part))
os.makedirs(out, exist_ok=True)
jobs = [(s, a) for s in seeds for a in arms]


def run(job):
    s, (name, b, env) = job
    e = dict(os.environ); e.update({"AHC_LOCAL": "1", "AHC_SKSTAT": "1"}); e.update(env)
    inp = os.path.join(ROOT, "external_tools", "in", f"{s:04d}.txt")
    with open(inp) as f:
        r = subprocess.run([b], stdin=f, capture_output=True, text=True, env=e)
    keep = [l[:600] for l in r.stderr.splitlines() if l.startswith(("SK ", "E=", "stencilMoves", "RW "))]
    with open(os.path.join(out, f"v{name}_{s}.txt"), "w") as g:
        g.write("\n".join(keep) + "\n")


with ThreadPoolExecutor(P) as ex:
    list(ex.map(run, jobs))
