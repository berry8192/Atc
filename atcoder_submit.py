#!/usr/bin/env python3
"""AtCoder 提出スクリプト (oj の Cookie を流用)

oj submit は問題ページのパースに失敗することがある (AHC074: メモリ制限表記の変更で AssertionError)。
これは oj の Cookie (aclogin で登録した REVEL_SESSION) を使い、提出フォームへ直接 POST する。

使い方:
  python3 atcoder_submit.py submit ahc074 ahc074_a ahc074/00_base.cc [--lang 6017]
  python3 atcoder_submit.py status ahc074 [-n 5]     # 自分の最近の提出一覧
  python3 atcoder_submit.py langs ahc074             # 言語 ID 一覧 (C++/Rust/Python)

言語 ID (2026-10 時点): 6017 = C++23 (GCC 15.2.0), 6116 = C++23 (Clang 21.1.0), 6088 = Rust 1.89.0
"""
import argparse
import html
import re
import sys

import bs4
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
        cmd_status(sess, a)
    else:
        alerts = [x.get_text(" ", strip=True) for x in bs4.BeautifulSoup(r.text, "html.parser").select(".alert")]
        sys.exit("submit failed (rate limit / 30分間隔 / Turnstile?): %s" % " / ".join(alerts))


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
    a = ap.parse_args()
    with new_session_with_our_user_agent(path=default_cookie_path) as sess:
        {"submit": cmd_submit, "status": cmd_status, "langs": cmd_langs}[a.cmd](sess, a)


if __name__ == "__main__":
    main()
