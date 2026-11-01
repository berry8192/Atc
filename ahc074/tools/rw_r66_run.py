#!/usr/bin/env python3
"""第66回: bin/rw_r66 (08v + TRB) を arm ごとに回して TRB 行を保存する。
使い方: python3 tools/rw_r66_run.py <outdir> <lo-hi> <P> <arm=ENV=v,...> ...  (共通 env は RW_COMMON)"""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.environ.get("RW_BIN", os.path.join(ROOT, "bin", "rw_r66"))
out, ss, P = sys.argv[1], sys.argv[2], int(sys.argv[3])
arms = []
for a in sys.argv[4:]:
    name, _, envs = a.partition("=")
    arms.append((name, dict(kv.split("=", 1) for kv in envs.split(",") if kv)))
lo, hi = map(int, ss.split("-")); seeds = range(lo, hi + 1)
common = dict(kv.split("=", 1) for kv in os.environ.get("RW_COMMON", "").split() if kv)
os.makedirs(out, exist_ok=True)
def run(job):
    s, (name, env) = job
    e = dict(os.environ); e.update({"AHC_LOCAL": "1", "AHC_TRACE": "1"}); e.update(common); e.update(env)
    with open(os.path.join(ROOT, "external_tools", "in", f"{s:04d}.txt")) as f:
        r = subprocess.run([BIN], stdin=f, capture_output=True, text=True, env=e)
    keep = [l for l in r.stderr.splitlines() if l.startswith(("TRB", "TRC", "RANKS", "E=", "SHX", "08s:", "SK ", "PRK", "RW66", "RW68", "RW69"))]
    open(os.path.join(out, f"v{name}_{s}.txt"), "w").write("\n".join(keep) + "\n")
with ThreadPoolExecutor(P) as ex:
    list(ex.map(run, [(s, a) for s in seeds for a in arms]))
