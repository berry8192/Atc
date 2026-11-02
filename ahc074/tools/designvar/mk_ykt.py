# 08yk_plan.cc から ykt.cc (目標ごとの手数を PT_OUT のファイルへ足す写し) を作る: python3 mk_ykt.py <08yk_plan.cc> <ykt.cc>
import sys
src = open(sys.argv[1]).read()
a1 = "        auto ops = MODE == 2 ? (GROUP ? solveGroup(Tm, a)"
assert src.count(a1) == 1
src = src.replace(a1, "        long long b0snap[5]; memcpy(b0snap, statB0, sizeof(b0snap));\n" + a1)
a2 = "        T += ops.size();\n"
assert src.count(a2) == 1
src = src.replace(a2, a2 + "        ptCnt[a]++; ptSum[a] += ops.size(); ptSq[a] += (double)ops.size() * ops.size(); for (int q = 0; q < 5; q++) ptB0[a][q] += statB0[q] - b0snap[q];\n")
a3 = '    cerr << "E=" << E << " T=" << T << endl;\n    return 0;\n}'
assert src.count(a3) == 1
src = src.replace(a3, '    if (getenv("PT_OUT")) { FILE* fp = fopen(getenv("PT_OUT"), "a"); for (int a = 0; a < P_; a++) fprintf(fp, "PT %d %lld %lld %.0f %lld %lld %lld %lld %lld\\n", a, ptCnt[a], ptSum[a], ptSq[a], ptB0[a][0], ptB0[a][1], ptB0[a][2], ptB0[a][3], ptB0[a][4]); fclose(fp); }\n' + a3)
a4 = "long long statB0[5],"
assert src.count(a4) == 1
src = src.replace(a4, "long long ptCnt[256], ptSum[256], ptB0[256][5]; double ptSq[256];\n" + a4)
open(sys.argv[2], 'w').write(src)
