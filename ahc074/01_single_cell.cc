// 01_single_cell: 窓ごとに「白1点の紙」「黒1点の紙」を用意し、
// 不一致の窓は見えている方を相方の直下へ差し込んで反転する。
// 1注文あたり操作数 = ハミング距離 (平均約32)。E=0 保証。
#include <bits/stdc++.h>
using namespace std;

int N, K, P, R;
vector<string> A;
vector<string> S;
vector<int> stk;  // 上から順の紙番号

string display() {
    string res(N, '0');
    vector<bool> done(N, false);
    for (int k : stk) {
        for (int j = 0; j < N; j++) {
            if (!done[j] && S[k][j] != '.') {
                done[j] = true;
                res[j] = S[k][j];
            }
        }
    }
    return res;
}

// 紙 k を取り出し、残りの上から d 枚の下へ差し込む
void apply_op(int k, int d) {
    stk.erase(find(stk.begin(), stk.end(), k));
    stk.insert(stk.begin() + d, k);
}

int main() {
    cin >> N >> K >> P >> R;
    A.resize(P);
    for (auto& a : A) cin >> a;

    // 紙 j: 窓 j のみ白, 紙 N+j: 窓 j のみ黒, 残りは全て穴
    S.assign(K, string(N, '.'));
    for (int j = 0; j < N; j++) {
        S[j][j] = '0';
        S[N + j][j] = '1';
    }
    for (auto& s : S) cout << s << '\n';
    cout.flush();
    stk.resize(K);
    iota(stk.begin(), stk.end(), 0);

    long long T = 0;
    int E = 0;
    for (int r = 0; r < R; r++) {
        int a;
        if (!(cin >> a) || a < 0) return 0;
        const string& target = A[a];
        string cur = display();
        vector<pair<int, int>> ops;
        for (int j = 0; j < N; j++) {
            if (cur[j] == target[j]) continue;
            int white = j, black = N + j;
            int pw = find(stk.begin(), stk.end(), white) - stk.begin();
            int pb = find(stk.begin(), stk.end(), black) - stk.begin();
            int v = pw < pb ? white : black;    // 見えている方
            int pv = min(pw, pb), po = max(pw, pb);
            int d = po;  // v を除くと相方は po-1 番目 → その下は d=po
            (void)pv;
            ops.push_back({v, d});
            apply_op(v, d);
        }
        if (display() != target) E++;
        T += ops.size();
        cout << ops.size() << '\n';
        for (auto [k, d] : ops) cout << k << ' ' << d << '\n';
        cout.flush();
    }
    cerr << "E=" << E << " T=" << T << endl;
    return 0;
}
