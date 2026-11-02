# 08yi_plan.cc -> pgtool.cc (plangap の道具)。使い方: python3 mkpg.py <src.cc> <out.cc>
import sys
src = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a, src.count(a))
    src = src.replace(a, b)
rep("int main() {\n", "#ifdef GAPTOOL\n#include \"tools/plangap.inc\"\n#endif\nint main() {\n")
rep("    gapInit();\n", "    gapInit(); pgInit();\n")
rep("        State gpre = cur; static bool gpp[K]; memcpy(gpp, painted, sizeof(painted));\n",
    "        State gpre = cur; static bool gpp[K]; memcpy(gpp, painted, sizeof(painted)); long long pgFb0 = statFbTrig;\n")
rep("        gapHook(r, a, gpre, gpp, ops, Tm);\n", "        gapHook(r, a, gpre, gpp, ops, Tm);\n        pgHook(r, a, gpre, gpp, ops, Tm, orders, pgFb0);\n")
rep('    cerr << "E=" << E << " T=" << T << endl;\n', '#ifdef GAPTOOL\n    pgFinal();\n#endif\n    cerr << "E=" << E << " T=" << T << endl;\n')
rep("                        bestOps = ops; bestS = s; bestSc = sc; bestPV = pv; bestPN = pn;\n",
    "                        bestOps = ops; bestS = s; bestSc = sc; bestPV = pv; bestPN = pn;\n#ifdef GAPTOOL\n                        BESTTAG.assign(TAGBUF, TAGBUF + min((size_t)4096, ops.size()));\n#endif\n")
rep("        bool ok = fbRescue(s0, pt0, T, b, bestOps, bestS, ptBest, ly);\n",
    "        bool ok = fbRescue(s0, pt0, T, b, bestOps, bestS, ptBest, ly);\n#ifdef GAPTOOL\n        BESTTAG.assign(bestOps.size(), \"fb\");\n#endif\n")
open(sys.argv[2], 'w').write(src)
