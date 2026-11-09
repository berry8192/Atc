#!/usr/bin/env python3
"""ブラウザで保存した提出ページ（.html）からコードを抜き出す。

保存したページは信用しないデータとして扱う（パースするだけで、実行しない）。
使い方:
  python3 -I tools/topcode/extract.py <保存した .html かそのフォルダ> ... --out others/top10
ファイル名は meta.json（fetch.py --list-only の出力）の提出 ID から「順位_名前_ID.cc」にする。
"""
import argparse
import glob
import json
import os
import re
import sys

import bs4


def code_of(html):
    soup = bs4.BeautifulSoup(html, "html.parser")
    pre = soup.select_one("#submission-code")
    if pre is None:
        return None, None
    lis = pre.find_all("li")
    code = "\n".join(li.get_text() for li in lis) if lis else pre.get_text()  # 「完全」保存だと 1 行ずつ li に分かれる
    m = re.search(r"/submissions/(\d+)", html)
    return code, (m.group(1) if m else None)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("inputs", nargs="+")
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    meta_p = os.path.join(a.out, "meta.json")
    meta = json.load(open(meta_p)) if os.path.exists(meta_p) else []
    by_sid = {x["sid"]: x for x in meta}
    files = []
    for p in a.inputs:
        files += sorted(glob.glob(os.path.join(p, "*.htm*"))) if os.path.isdir(p) else [p]
    for f in files:
        code, sid = code_of(open(f, encoding="utf-8", errors="replace").read())
        if code is None:
            print("%s: コードが見つからない" % f, file=sys.stderr)
            continue
        # ページ内の別の提出へのリンクで ID を取り違えないよう、meta の ID がページに出ているかで決める
        hit = [s for s in by_sid if ("/submissions/%s" % s) in open(f, encoding="utf-8", errors="replace").read()]
        x = by_sid.get(hit[0]) if len(hit) == 1 else None
        fn = "%02d_%s_%s.cc" % (x["rank"], x["user"], x["sid"]) if x else "unknown_%s.cc" % sid
        open(os.path.join(a.out, fn), "w").write(code)
        if x:
            x.update(file=fn, lines=code.count("\n") + 1)
        print("%-40s %7d 行 %8d byte  <- %s" % (fn, code.count("\n") + 1, len(code.encode()), os.path.basename(f)))
    json.dump(meta, open(meta_p, "w"), ensure_ascii=False, indent=1)


if __name__ == "__main__":
    main()
