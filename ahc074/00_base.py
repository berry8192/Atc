import sys


def main():
    inp = sys.stdin
    N, K, P, R = map(int, inp.readline().split())
    A = [inp.readline().strip() for _ in range(P)]

    # 設計: 紙 2j = 窓 j だけ白(0)、紙 2j+1 = 窓 j だけ黒(1)、残りは全部穴
    papers = []
    for j in range(N):
        for c in "01":
            s = ["."] * N
            s[j] = c
            papers.append("".join(s))
    while len(papers) < K:
        papers.append("." * N)
    sys.stdout.write("\n".join(papers) + "\n")
    sys.stdout.flush()

    # 初期は 紙0,1,...,K-1 の順なので、各窓で白紙が黒紙の上 -> 全窓 0
    cur = [0] * N
    for _ in range(R):
        line = inp.readline().strip()
        if line == "-1" or line == "":
            return
        a = int(line)
        target = A[a]
        ops = []
        for j in range(N):
            t = 1 if target[j] == "1" else 0
            if cur[j] != t:
                # 今上にある紙(窓 j で見えている)を一番下へ送る
                ops.append((2 * j + cur[j], K - 1))
                cur[j] ^= 1
        out = [str(len(ops))] + ["%d %d" % o for o in ops]
        sys.stdout.write("\n".join(out) + "\n")
        sys.stdout.flush()


main()
