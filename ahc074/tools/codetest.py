#!/usr/bin/env python3
"""AtCoder のコードテストで 1 回走らせる: python3 tools/codetest.py <contest> <src.cc> <input.txt> [--grep 正規表現]
結果の状態・時間・終了コードと、stderr のうち --grep に合う行を出す (提出は使わない)"""
import argparse, re, sys, time, bs4
from onlinejudge.utils import default_cookie_path
from onlinejudge_command.utils import new_session_with_our_user_agent
ap = argparse.ArgumentParser(); ap.add_argument("contest"); ap.add_argument("src"); ap.add_argument("input"); ap.add_argument("--grep", default="."); ap.add_argument("--lang", default="6017")
a = ap.parse_args()
B = "https://atcoder.jp/contests/%s/custom_test" % a.contest
with new_session_with_our_user_agent(path=default_cookie_path) as sess:
    soup = bs4.BeautifulSoup(sess.get(B).text, "html.parser")
    tok = soup.find("input", attrs={"name": "csrf_token"})["value"]
    r = sess.post(B + "/submit/json", data={"data.LanguageId": a.lang, "sourceCode": open(a.src).read(), "input": open(a.input).read(), "csrf_token": tok})
    if r.status_code != 200: sys.exit("post failed %d %s" % (r.status_code, r.text[:200]))
    for i in range(30):
        time.sleep(10)
        d = sess.get(B + "/json?reload=true").json()
        res = d.get("Result", {})
        if res.get("Status") == 3:
            print("time", res.get("TimeConsumption"), "exit", res.get("ExitCode"), "mem", res.get("MemoryConsumption"))
            for l in (d.get("Stderr") or "").splitlines():
                if re.search(a.grep, l): print(l[:400])
            break
    else: print("timeout waiting for result")
