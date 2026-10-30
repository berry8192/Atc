// 00_base: 00_base.py の C++ 移植。
// 紙 2j = 窓 j だけ白、紙 2j+1 = 窓 j だけ黒、残りは全て穴。
// 不一致の窓は、見えている紙(上側)を一番下へ送って反転する。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K, P, R;
    cin >> N >> K >> P >> R;
    vector<string> A(P);
    for (auto& a : A) cin >> a;

    string out;
    for (int k = 0; k < K; k++) {
        string s(N, '.');
        if (k < 2 * N) s[k / 2] = "01"[k % 2];
        out += s + '\n';
    }
    cout << out << flush;

    // 初期は紙 0,1,...,K-1 の順なので、各窓で白紙が黒紙の上 → 全窓 0
    vector<int> cur(N, 0);
    for (int r = 0; r < R; r++) {
        int a;
        if (!(cin >> a) || a < 0) return 0;
        const string& target = A[a];
        vector<pair<int, int>> ops;
        for (int j = 0; j < N; j++) {
            int t = target[j] - '0';
            if (cur[j] != t) {
                ops.push_back({2 * j + cur[j], K - 1});
                cur[j] ^= 1;
            }
        }
        string res = to_string(ops.size()) + '\n';
        for (auto& [k, d] : ops) res += to_string(k) + ' ' + to_string(d) + '\n';
        cout << res << flush;
    }
    return 0;
}
