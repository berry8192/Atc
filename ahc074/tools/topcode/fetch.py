#!/usr/bin/env python3
"""コンテスト終了後に、順位表の上位 N 人の「最後の提出（CE を除く）」のコードを取ってくる。

提出はしない（読むだけ）。1 リクエストごとに間を空ける。
2026-11-09: 提出の詳細ページ（コード）は CloudFront に 403 で止められる → --list-only で URL だけまとめ、コードはブラウザで見る。
使い方:
  python3 tools/topcode/fetch.py standings/ahc074_with_ai_XXXX.json --n 10 --out others/top10
"""
import argparse
import json
import os
import re
import sys
import time

import bs4
from onlinejudge.utils import default_cookie_path
from onlinejudge_command.utils import new_session_with_our_user_agent

BASE = "https://atcoder.jp/contests/ahc074"
TASK = "ahc074_a"
EXT = {"C++": "cc", "Rust": "rs", "Python": "py", "PyPy": "py", "Java": "java", "Go": "go", "C#": "cs", "Nim": "nim"}


def ext_of(lang):
    for k, v in EXT.items():
        if lang.startswith(k):
            return v
    return "txt"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("snapshot")
    ap.add_argument("--n", type=int, default=10)
    ap.add_argument("--out", required=True)
    ap.add_argument("--sleep", type=float, default=1.5)
    ap.add_argument("--list-only", action="store_true", help="コードのページは取らず、提出の URL だけまとめる")
    a = ap.parse_args()
    d = json.load(open(a.snapshot))
    rows = [x for x in d["StandingsData"] if x["TotalResult"]["Count"] > 0][: a.n]
    os.makedirs(a.out, exist_ok=True)
    meta = []
    with new_session_with_our_user_agent(path=default_cookie_path) as sess:
        for x in rows:
            user = x["UserScreenName"]
            url = "%s/submissions?f.Task=%s&f.User=%s" % (BASE, TASK, user)
            r = sess.get(url)
            r.raise_for_status()
            time.sleep(a.sleep)
            soup = bs4.BeautifulSoup(r.text, "html.parser")
            pick = None
            for tr in soup.select("table tbody tr"):
                tds = tr.find_all("td")
                if len(tds) < 7:
                    continue
                status = tds[6].get_text(" ", strip=True)
                if status.startswith("CE") or status.startswith("WJ"):
                    continue
                link = tr.find("a", href=re.compile(r"/submissions/\d+$"))
                pick = dict(time=tds[0].get_text(strip=True), lang=tds[3].get_text(strip=True),
                            score=tds[4].get_text(strip=True), size=tds[5].get_text(strip=True), status=status,
                            sid=link["href"].rsplit("/", 1)[1])
                break
            if pick is None:
                print("%-20s: 提出が見つからない" % user, file=sys.stderr)
                continue
            pick.update(rank=x["Rank"], user=user, url="%s/submissions/%s" % (BASE, pick["sid"]), nsub=x["TotalResult"]["Count"])
            if a.list_only:
                meta.append(pick)
                print("%2d %-16s %-28s score %-10s %-8s %s" % (x["Rank"], user, pick["lang"], pick["score"], pick["size"], pick["url"]))
                continue
            r = sess.get(pick["url"])
            r.raise_for_status()
            time.sleep(a.sleep)
            pre = bs4.BeautifulSoup(r.text, "html.parser").select_one("#submission-code")
            if pre is None:
                print("%-20s: コードが見えない (sid %s)" % (user, pick["sid"]), file=sys.stderr)
                continue
            code = pre.get_text()
            fn = "%02d_%s_%s.%s" % (x["Rank"], user, pick["sid"], ext_of(pick["lang"]))
            open(os.path.join(a.out, fn), "w").write(code)
            pick.update(file=fn, lines=code.count("\n") + 1)
            meta.append(pick)
            print("%2d %-16s %-28s score %-10s %5d 行  %s" % (x["Rank"], user, pick["lang"], pick["score"], pick["lines"], fn))
    json.dump(meta, open(os.path.join(a.out, "meta.json"), "w"), ensure_ascii=False, indent=1)


if __name__ == "__main__":
    main()
