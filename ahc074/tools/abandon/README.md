# 遅い側に回す目標の、借りられる紙の数え上げ（2026-11-05）

- 設計を作る: `AHC_LOCAL=1 AHC_GS=<8|12|16|20> AHC_DCACHE=<dir>/dc_<GS>_<seed>/ ./08yp < in_big/in/<seed>.txt 2> <dir>/st_<GS>_<seed>.txt`
- 数える: `python3 tools/abandon/borrow.py <dir>`（自分の主の紙以外で、色を持つビットがすべて目標と合う紙があるか。2 枚重ねも見るが、下の紙は条件を足すだけなので 1 枚より良くならない）
