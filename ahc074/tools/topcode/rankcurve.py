#!/usr/bin/env python3
"""順位表の各人の最後の提出（CE を除く）の点（暫定 50 ケースの絶対スコアの合計）を集め、
「1 注文あたりの手数 → 何位相当」の表を作る。提出はしない（提出一覧のページを読むだけ）。

  python3 tools/topcode/rankcurve.py standings/ahc074_with_ai_XXXX.json --ranks 1-60,65-300:5 --out notes_top/rankcurve.tsv
"""
import argparse
import json
import re
import time

import bs4
from onlinejudge.utils import default_cookie_path
from onlinejudge_command.utils import new_session_with_our_user_agent

BASE = "https://atcoder.jp/contests/ahc074"


def parse_ranks(s):
    out = []
    for part in s.split(","):
        step = 1
        if ":" in part:
            part, st = part.split(":"); step = int(st)
        a, b = (part.split("-") + [part])[:2]
        out += list(range(int(a), int(b) + 1, step))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("snapshot")
    ap.add_argument("--ranks", default="1-60,65-300:5")
    ap.add_argument("--out", required=True)
    ap.add_argument("--sleep", type=float, default=1.5)
    a = ap.parse_args()
    d = json.load(open(a.snapshot))
    rows = [x for x in d["StandingsData"] if x["TotalResult"]["Count"] > 0]
    want = set(parse_ranks(a.ranks))
    done = {}
    try:
        for line in open(a.out):
            if line[0].isdigit():
                r, u = line.split("\t")[:2]; done[u] = line
    except FileNotFoundError:
        pass
    with new_session_with_our_user_agent(path=default_cookie_path) as sess, open(a.out, "a") as f:
        for x in rows:
            if x["Rank"] not in want or x["UserScreenName"] in done:
                continue
            u = x["UserScreenName"]
            r = sess.get("%s/submissions?f.Task=ahc074_a&f.User=%s" % (BASE, u))
            time.sleep(a.sleep)
            if r.status_code != 200:
                print("skip", u, r.status_code); continue
            for tr in bs4.BeautifulSoup(r.text, "html.parser").select("table tbody tr"):
                tds = tr.find_all("td")
                if len(tds) < 7:
                    continue
                stt = tds[6].get_text(" ", strip=True)
                if stt.startswith("CE") or stt.startswith("WJ"):
                    continue
                sc = int(re.sub(r"\D", "", tds[4].get_text()) or 0)
                rel = x["TotalResult"]["Score"] / 100 / 1e9 / 50
                line = "%d\t%s\t%d\t%.4f\t%.4f\t%s\n" % (x["Rank"], u, sc, sc / 50 / 1024, rel, stt)
                f.write(line); f.flush(); print(line, end="")
                break


if __name__ == "__main__":
    main()
