#!/usr/bin/env python3
"""ランダム枝探索のくじ: TREE.md からノードを1つ、考え方（操作）を1つランダムに選ぶ。

使い方: python3 tools/pick_node.py [--seed N]
  選んだ結果は random_walk.log に追記する（同じくじを引き直していないかの記録）。
"""
import argparse
import datetime
import os
import random
import re

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
TREE_RE = re.compile(r"^(\s*)- (\S+) \[(\w+)\] (.*)$")

OPS = [
    ("前提を固定する", "そのノードの前提を1つ選び「必ず成り立つ」と固定して、その下での最良の形を考える"),
    ("極端な例", "定数や条件を極端にする（窓1つ、目標2種、紙が無限、全面紙だけ、穴だらけ等）と何が起きるかを見る"),
    ("逆にする", "向きを反転する（上げる↔下げる、色↔穴、浅い↔深い、紙→目標の対応を目標→紙に等）"),
    ("制約を外す", "制約を1つ外したときの理想値を出し、どの制約がどれだけ効いているかを測る"),
    ("組み合わせる", "もう1つのノード（下に表示）と組み合わせて新しい形を作る"),
    ("下界を考える", "その枠組みで手数がこれ以上減らせない理由（下界）を見積もる・証明する"),
    ("小さく厳密に解く", "窓や紙を減らした小さい版を総当たり・厳密計算で解き、最適解の形から学ぶ"),
]


# ツリーの外の「問題文の事実」。ノードと混ぜて引く（同じ枠組みの中を回り続けないため）
FACTS = [
    ("F1", "fact", "各バーコードの黒はちょうど32個（白黒同数）。補色も重み32"),
    ("F2", "fact", "次の注文は直前と必ず違う（255 種から一様）"),
    ("F3", "fact", "1注文の操作は 2K=384 回まで（ほぼ無制限）"),
    ("F4", "fact", "全て穴の紙も使える（見えないので動かせない紙）"),
    ("F5", "fact", "初期の重ね順は 0..K-1 だが、紙の番号に何を割り当てるかは自由"),
    ("F6", "fact", "動かせるのはどこかの窓で一番上に見えている紙だけ。差し込む深さは自由"),
    ("F7", "fact", "表示を判定するのは注文の最後だけ。途中はどんな表示でもよい"),
    ("F8", "fact", "K=3N, P=4N, R=4P（定数は全ケース固定、ランダムなのは目標集合と注文列だけ）"),
    ("F9", "fact", "誤り1回は 2K=384 手分。1注文の平均手数の約30倍"),
]
FACT_RATE = 0.25


def load_nodes():
    nodes = []
    in_tree = False
    with open(os.path.join(ROOT, "TREE.md"), encoding="utf-8") as f:
        for line in f:
            if line.startswith("## ツリー"):
                in_tree = True
                continue
            if not in_tree:
                continue
            m = TREE_RE.match(line.rstrip("\n"))
            if m and m.group(2) != "R":
                nodes.append((m.group(2), m.group(3), m.group(4)))
    return nodes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--seed", type=int, default=None)
    args = ap.parse_args()
    rng = random.Random(args.seed)
    nodes = load_nodes()
    node = rng.choice(FACTS) if rng.random() < FACT_RATE else rng.choice(nodes)
    op = rng.choice(OPS)
    lines = [f"ノード: {node[0]} [{node[1]}] {node[2]}", f"操作: {op[0]} — {op[1]}"]
    if op[0] == "組み合わせる":
        other = rng.choice([n for n in nodes if n[0] != node[0]])
        lines.append(f"相手: {other[0]} [{other[1]}] {other[2]}")
    print("\n".join(lines))
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    with open(os.path.join(ROOT, "random_walk.log"), "a", encoding="utf-8") as f:
        f.write(f"{stamp}\t" + " | ".join(lines) + "\n")


if __name__ == "__main__":
    main()
