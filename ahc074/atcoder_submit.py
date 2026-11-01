#!/usr/bin/env python3
"""AtCoder 提出スクリプト (oj の Cookie を流用)

oj submit は問題ページのパースに失敗することがある (AHC074: メモリ制限表記の変更で AssertionError)。
これは oj の Cookie (aclogin で登録した REVEL_SESSION) を使い、提出フォームへ直接 POST する。

使い方:
  python3 atcoder_submit.py submit ahc074 ahc074_a 00_base.cc [--lang 6017]
  python3 atcoder_submit.py status ahc074 [-n 5]     # 自分の最近の提出一覧
  python3 atcoder_submit.py langs ahc074             # 言語 ID 一覧 (C++/Rust/Python)
  python3 atcoder_submit.py standings ahc074 [--div with_ai] [--user berry]
                                                     # 部門別順位表: 自分の順位・上位・分布。standings/ にスナップショット保存

言語 ID (2026-10 時点): 6017 = C++23 (GCC 15.2.0), 6116 = C++23 (Clang 21.1.0), 6088 = Rust 1.89.0
"""
import argparse
import time
import datetime
import html
import json
import os
import re
import sys

import bs4
import requests
from onlinejudge.utils import default_cookie_path
from onlinejudge_command.utils import new_session_with_our_user_agent

BASE = "https://atcoder.jp/contests/{}"


def get(sess, url):
    r = sess.get(url)
    r.raise_for_status()
    if "/login" in r.url:
        sys.exit("not logged in: aclogin --tools oj で REVEL_SESSION を登録し直してください")
    return r


def cmd_langs(sess, a):
    r = get(sess, BASE.format(a.contest) + "/submit")
    seen = set()
    for v, t in re.findall(r'<option value="(\d+)"[^>]*>([^<]*)</option>', r.text):
        t = html.unescape(t)
        if (v, t) not in seen and re.search(r"C\+\+|Rust|Python", t):
            seen.add((v, t))
            print(v, t)


def cmd_status(sess, a):
    r = get(sess, BASE.format(a.contest) + "/submissions/me")
    soup = bs4.BeautifulSoup(r.text, "html.parser")
    rows = soup.select("table tbody tr")
    if not rows:
        print("no submissions")
    for tr in rows[: a.n]:
        tds = [td.get_text(" ", strip=True) for td in tr.find_all("td")]
        link = tr.find("a", href=re.compile(r"/submissions/\d+$"))
        # 提出日時 / 問題 / ユーザ / 言語 / 得点 / コード長 / 結果 / 実行時間 / メモリ
        print(" | ".join(tds[:1] + tds[4:5] + tds[6:8]), "| https://atcoder.jp" + link["href"] if link else "")


def cmd_submit(sess, a):
    code = open(a.file, "rb").read()
    url = BASE.format(a.contest) + "/submit"
    r = get(sess, url)
    soup = bs4.BeautifulSoup(r.text, "html.parser")
    form = soup.find("form", action="/contests/{}/submit".format(a.contest))
    if not form:
        sys.exit("submit form not found")
    token = form.find("input", attrs={"name": "csrf_token"})
    if not token:
        sys.exit("csrf_token not found")
    data = {
        "data.TaskScreenName": a.task,
        "data.LanguageId": str(a.lang),
        "sourceCode": code.decode(),
        "csrf_token": token["value"],
    }
    if not a.yes:
        print("submit %s → %s/%s (lang %s)? [y/N] " % (a.file, a.contest, a.task, a.lang), end="", flush=True)
        if sys.stdin.readline().strip().lower() != "y":
            sys.exit("aborted")
    r = sess.post(url, data=data)
    if "/submissions/me" in r.url:
        print("submitted:", r.url)
        a.n = 1
        try:
            time.sleep(5)  # 提出直後の確認は 429 (アクセス過多) になりやすい
            cmd_status(sess, a)
        except requests.exceptions.HTTPError as e:
            print("提出は送信済み。状況の確認は 429 などで失敗:", e)
    else:
        alerts = [x.get_text(" ", strip=True) for x in bs4.BeautifulSoup(r.text, "html.parser").select(".alert")]
        sys.exit("submit failed (rate limit / 30分間隔 / Turnstile?): %s" % " / ".join(alerts))


def cmd_standings(sess, a):
    r = get(sess, BASE.format(a.contest) + "/standings/%s/json" % a.div)
    d = r.json()
    rows = d["StandingsData"]
    sub = [x for x in rows if x["TotalResult"]["Count"] > 0]
    ncase = 50  # 暫定テストのケース数
    to_case = lambda sc: sc / 100 / 1e9 / ncase  # 1ケースあたり順位スコア (0..1)
    os.makedirs(a.out, exist_ok=True)
    stamp = datetime.datetime.now().strftime("%Y%m%d%H%M%S")
    snap = os.path.join(a.out, "%s_%s_%s.json" % (a.contest, a.div, stamp))
    json.dump(d, open(snap, "w"))
    print("division: %s  submitted: %d / registered: %d  (snapshot: %s)" % (a.div, len(sub), len(rows), snap))
    me = [x for x in rows if x["UserScreenName"] == a.user]
    if me and me[0]["TotalResult"]["Count"] > 0:
        m = me[0]
        v = to_case(m["TotalResult"]["Score"])
        better = sum(1 for x in sub if x["TotalResult"]["Score"] > m["TotalResult"]["Score"])
        print("me (%s): rank %d / %d  per-case %.4f  (上位 %.1f%%、各ケースで約 %.0f%% の人が自分より良い)" % (
            a.user, m["Rank"], len(sub), v, 100 * m["Rank"] / len(sub), 100 * (1 - v)))
        print("  自分より上: %d 人" % better)
    else:
        print("me (%s): 未提出または見つからない" % a.user)
    vals = sorted((to_case(x["TotalResult"]["Score"]) for x in sub), reverse=True)
    if vals:
        qs = [0, 0.01, 0.05, 0.1, 0.25, 0.5, 0.75]
        print("per-case 分布: " + "  ".join("top%g%%=%.3f" % (100 * q, vals[min(len(vals) - 1, int(q * len(vals)))]) for q in qs))
    print("top %d:" % a.n)
    for x in sub[: a.n]:
        print("  %4d  %-20s per-case %.4f  submits %d" % (x["Rank"], x["UserScreenName"], to_case(x["TotalResult"]["Score"]),
                                                       x["TotalResult"]["Count"]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("submit")
    p.add_argument("contest")
    p.add_argument("task")
    p.add_argument("file")
    p.add_argument("--lang", type=int, default=6017)
    p.add_argument("-y", "--yes", action="store_true")
    p = sub.add_parser("status")
    p.add_argument("contest")
    p.add_argument("-n", type=int, default=5)
    p = sub.add_parser("langs")
    p.add_argument("contest")
    p = sub.add_parser("standings")
    p.add_argument("contest")
    p.add_argument("--div", default="with_ai", choices=["with_ai", "human_only"])
    p.add_argument("--user", default="berry")
    p.add_argument("-n", type=int, default=10)
    p.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "standings"))
    a = ap.parse_args()
    with new_session_with_our_user_agent(path=default_cookie_path) as sess:
        {"submit": cmd_submit, "status": cmd_status, "langs": cmd_langs, "standings": cmd_standings}[a.cmd](sess, a)


if __name__ == "__main__":
    main()
