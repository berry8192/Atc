# AHC074 参加メモ

## ルール（長期AHC 生成AI利用ルール）

https://info.atcoder.jp/entry/long-ahc-llm-rules-ja

- **With AI 部門**で参加（生成AIを使う前に部門選択が必要）
- 自作 or 誰でも使えるAI/ハーネスはOK。他人が開発した非公開モデル・ハーネスはNG
- 相談・コード共有禁止などは通常AHCと同じ
- コンテスト期間中のビジュアライズ結果共有・解法言及は禁止

## 問題概要

- N=64窓, K=192紙, P=256バーコード(各1が32個), R=1024注文（reactive）
- 紙の模様を `0/1/.` で設計 → 各注文で「見えている紙」を任意深さへ差し込む操作を ≤2K 回
- 絶対スコア = 2K·E + T（小さいほど良い、順位スコア制）
- 誤り1回 = 384操作分。基本は E=0 前提で T 最小化

## 環境・運用

- TL 2秒、AtCoder の言語は C++23（ローカルは g++ 9.4 → `-std=c++17` で書く）
- 提出: `oj submit https://atcoder.jp/contests/ahc074/tasks/ahc074_a X.cc --language <C++23のID>`（終了 11/9 19:00 が近づいてから）
- 進め方: `../AHC_PROCESS.md`、ログ: `LOG.md`
- テスト: `bash test.sh NN_x.cc [seeds] [par]`、分析: `python3 analyze.py [--diff A B] [--feat]`
