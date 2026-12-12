// コンテスト開始前に生成AIで作成されたコード
// https://github.com/berry8192/Atc/blob/main/abctmp/A.cc

#include <bits/stdc++.h>
using namespace std;

// ========== 型定義 ==========
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vvi = vector<vi>;
using vvll = vector<vll>;
using vs = vector<string>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using tii = tuple<int, int>;
using tiii = tuple<int, int, int>;
using tiiii = tuple<int, int, int, int>;
using tll = tuple<ll, ll>;
using tlll = tuple<ll, ll, ll>;
using tllll = tuple<ll, ll, ll, ll>;
using vtii = vector<tii>;
using vtiii = vector<tiii>;
using vtiiii = vector<tiiii>;
using vtll = vector<tll>;
using vtlll = vector<tlll>;
using vtllll = vector<tllll>;

// ========== 定数 ==========
const int INF = 2e9;
const ll LINF = 1e18;
const int MOD = 1000000007;
const int MOD2 = 998244353;
const double EPS = 1e-9;
const double PI = acos(-1.0);

// ========== マクロ ==========
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rep1(i, n) for (int i = 1; i <= (int)(n); i++)
#define rep3(i, n, m) for (int i = m; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)
#define rrep1(i, n) for (int i = (int)(n); i >= 1; i--)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((int)(x).size())
#define pb push_back
#define eb emplace_back
#define fi first
#define se second

// ========== デバッグ ==========
#ifdef LOCAL
#define debug(...) debug_print(#__VA_ARGS__, __VA_ARGS__)
template <typename T> void debug_print(const char *name, T &&arg) {
    cerr << name << " = " << arg << endl;
}
template <typename T, typename... Args>
void debug_print(const char *names, T &&arg, Args &&...args) {
    const char *comma = strchr(names, ',');
    cerr.write(names, comma - names) << " = " << arg << ", ";
    debug_print(comma + 1, args...);
}
#else
#define debug(...) void(0)
#endif

// ========== 入出力高速化 ==========
struct FastIO {
    FastIO() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
        cout << fixed << setprecision(10);
    }
} fast_io;

// ========== 入出力補助 ==========

// vector出力
template <typename T> ostream &operator<<(ostream &os, const vector<T> &v) {
    for (int i = 0; i < sz(v); i++) {
        os << v[i];
        if (i < sz(v) - 1)
            os << " ";
    }
    return os;
}

// vector入力
template <typename T> istream &operator>>(istream &is, vector<T> &v) {
    for (T &x : v)
        is >> x;
    return is;
}

// pair入力
template <typename T, typename U>
istream &operator>>(istream &is, pair<T, U> &p) {
    is >> p.first >> p.second;
    return is;
}

// https://scrapbox.io/pocala-kyopro/%E8%BB%A2%E5%80%92%E6%95%B0
struct BIT {
  private:
    vector<ll> bit;
    int N;

  public:
    BIT(int size) {
        N = size;
        bit.resize(N + 1);
    }

    // 一点更新です
    void add(ll a, ll w) {
        for (ll x = a; x <= N; x += x & -x)
            bit[x] += w;
    }

    // 1~Nまでの和を求める。
    ll sum(ll a) {
        ll ret = 0;
        for (ll x = a; x > 0; x -= x & -x)
            ret += bit[x];
        return ret;
    }
};
// ========== メイン関数 ==========

void solve() {
    // ここに問題を解くコードを書く

    int n;
    ll k; // K は最大 N(N+1)/2 ≒ 5e9 なので ll
    cin >> n >> k;

    vll a(n);
    cin >> a;
    const ll total = (ll)n * (n + 1) / 2;

    // 平均が m 以上の区間の個数を数える
    // 平均 >= m ⇔ (A_l-m)+...+(A_r-m) >= 0 ⇔ c[r] - c[l-1] >= 0
    // つまり i<j かつ c[i] <= c[j] となる (i,j) の個数 (i,j は 0..n)
    auto count_ge = [&](ll m) -> ll {
        vll c(n + 1, 0); // 最大 1e5 * 1e9 なので ll
        rep(i, n) c[i + 1] = c[i] + (a[i] - m);
        // c は負や巨大な値になるので座標圧縮してから BIT に入れる
        vll z = c;
        sort(all(z));
        z.erase(unique(all(z)), z.end());
        BIT bit(sz(z));
        ll cnt = 0;
        rep(j, n + 1) { // c[0]..c[n] の n+1 個すべて
            int id = lower_bound(all(z), c[j]) - z.begin() + 1; // 1-indexed
            cnt += bit.sum(id); // 先に入れた c[i] のうち c[j] 以下の個数
            bit.add(id, 1);
        }
        return cnt;
    };

    // X >= m ⇔ 平均が m 未満の区間が K-1 個以下
    //        ⇔ 平均が m 以上の区間が total-K+1 個以上
    // mi は常に条件を満たす、ma は常に満たさない
    ll mi = 1, ma = 1000000001;
    while (ma - mi > 1) {
        ll mid = (mi + ma) / 2;
        if (count_ge(mid) >= total - k + 1) {
            mi = mid;
        } else {
            ma = mid;
        }
    }
    cout << mi << endl;
}

int main() {
    // 単一テストケース
    solve();

    // 複数テストケース用（コメントアウト）

    // int t;
    // cin >> t;
    // while (t--) {
    //     solve();
    // }

    return 0;
}