// AtCoder の判定機でスレッドが並列に走るかを確かめる試験 (コードテスト用)。各スレッドが約 0.4 s ぶんの計算をする
#include <bits/stdc++.h>
#include <sys/resource.h>
using namespace std;
volatile unsigned long long sink;
unsigned long long work(unsigned long long n) { unsigned long long x = 88172645463325252ULL, s = 0; for (unsigned long long i = 0; i < n; i++) { x ^= x << 7; x ^= x >> 9; s += x; } return s; }
int main() {
    auto now = [] { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); };
    printf("hardware_concurrency=%u\n", thread::hardware_concurrency());
    double t0 = now(); sink = work(400000000ULL); double base = now() - t0;
    printf("1 thread: %.3f s\n", base);
    for (int nt : {2, 4, 8}) {
        double t1 = now();
        vector<thread> th; for (int i = 0; i < nt; i++) th.emplace_back([] { sink = work(400000000ULL); });
        for (auto& t : th) t.join();
        printf("%d threads (same work each): wall %.3f s (ratio %.2f)\n", nt, now() - t1, (now() - t1) / base);
    }
    rusage ru; getrusage(RUSAGE_SELF, &ru);
    printf("cpu user %.3f s\n", ru.ru_utime.tv_sec + ru.ru_utime.tv_usec * 1e-6);
}
