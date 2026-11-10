# コードテスト用の一時版を作る: python3 tools/yn/mk_ct.py <src.cc> <out.cc> [bench <NB> <reps> <variants>]
#   既定: AHC_LOCAL・AHC_VERIFY の既定を 1 に (時間で決める既定の道を 1 回)。
#   bench: 組分けの直前で、同じ始めの状態から反復固定 NB 回の組分けを AHC_YN = variants の各値で reps 回ずつ交互に回し、ns/反復を出す (YNB 行)
import sys
src, out = sys.argv[1], sys.argv[2]
s = open(src).read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old[:100], s.count(old))
    s = s.replace(old, new)
rep('LOCAL = (int)envd("AHC_LOCAL", 0);', 'LOCAL = (int)envd("AHC_LOCAL", 1);')
rep('VERIFY = (int)envd("AHC_VERIFY", 0);', 'VERIFY = (int)envd("AHC_VERIFY", 1);')
if len(sys.argv) > 3 and sys.argv[3] == 'bench':
    # 変種は "AHC_YN=0" や "AHC_YNV=3" (";" で複数)。終わったら exit(0) (計画は回さない)
    NB, R, V = sys.argv[4], int(sys.argv[5]), sys.argv[6].split(',')
    old = """                if (N == 64 && GPS > 0 && NNP > 0 && NNK <= 4 && max(T0g, T1g) < 7 && envd("AHC_FX4", 1) != 0) GF.run4(rg, DTIME, IT1, tG0, tG1);"""
    new = """                if (N == 64 && GPS > 0 && NNP > 0 && NNK <= 4 && max(T0g, T1g) < 7 && envd("AHC_FX4", 1) != 0) {
                    { static GroupFast G2; const char* VV[] = {%s}; const int NV = %d;
                      for (int rr = 0; rr < %d; rr++) for (int vi = 0; vi < NV; vi++) {
                        const int v = (rr & 1) ? NV - 1 - vi : vi;
                        vector<string> keys; { string t = VV[v]; size_t p0 = 0; while (p0 < t.size()) { size_t p1 = t.find(';', p0); if (p1 == string::npos) p1 = t.size(); string kv = t.substr(p0, p1 - p0); size_t e = kv.find('='); setenv(kv.substr(0, e).c_str(), kv.substr(e + 1).c_str(), 1); keys.push_back(kv.substr(0, e)); p0 = p1 + 1; } }
                        G2 = GF; XR64 r2 = rg;
                        auto b0 = chrono::steady_clock::now(); G2.run4(r2, false, (long long)%s, 0, 1);
                        double bt = chrono::duration<double>(chrono::steady_clock::now() - b0).count();
                        cerr << "YNB " << VV[v] << " rep=" << rr << " ns/it=" << bt / %s * 1e9 << " slow=" << G2.fxSlowN << " exact=" << G2.fxExN << " x=" << r2.x << endl;
                        for (auto& k : keys) unsetenv(k.c_str()); }
                      cerr.flush(); exit(0); }
                    GF.run4(rg, DTIME, IT1, tG0, tG1);
                }""" % (','.join('"%s"' % v for v in V), len(V), R, NB, NB)
    rep(old, new)
open(out, 'w').write(s)
print('ok', out)
