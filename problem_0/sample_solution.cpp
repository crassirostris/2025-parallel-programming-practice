#include <bits/stdc++.h>
using namespace std;

using u64 = uint64_t;
using u128 = unsigned __int128;

u64 power(u64 b, u64 e, u64 m) {
    u64 r = 1;
    for (; e; e >>= 1) {
        if (e & 1) r = (u128)r * b % m;
        b = (u128)b * b % m;
    }
    return r;
}

bool is_prime(u64 n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }

    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = power(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool c = false;
        for (int i = 1; i < s; ++i) {
            x = (u128)x * x % n;
            if (x == n - 1) { c = true; break; }
        }
        if (!c) return false;
    }
    return true;
}

u64 brent(u64 n, u64 seed) {
    u64 y = 2, c = seed, m = 128, g = 1, r = 1, q = 1, x = 0, ys = 0;
    auto f = [&](u64 v) { return ((u128)v * v + c) % n; };

    while (g == 1) {
        x = y;
        for (u64 i = 0; i < r; ++i) y = f(y);
        for (u64 k = 0; k < r && g == 1; k += m) {
            ys = y;
            for (u64 i = 0; i < min(m, r - k); ++i) {
                y = f(y);
                q = (u128)q * (x > y ? x - y : y - x) % n;
            }
            g = gcd(q, n);
        }
        r <<= 1;
    }
    if (g == n) {
        while (true) {
            ys = f(ys);
            g = gcd(x > ys ? x - ys : ys - x, n);
            if (g > 1) break;
        }
    }
    return g;
}

void factor(u64 n, vector<u64>& res) {
    if (n == 1) return;
    if (is_prime(n)) { res.push_back(n); return; }

    u64 d = n;
    int t_cnt = thread::hardware_concurrency();
    if (!t_cnt) t_cnt = 4;

    atomic<u64> found(0);
    vector<jthread> threads;
    for (int i = 0; i < t_cnt; ++i) {
        threads.emplace_back([&, i] {
            while (!found.load()) {
                u64 f = brent(n, i + 1 + rand());
                if (f > 1 && f < n) {
                    u64 exp = 0;
                    if (found.compare_exchange_strong(exp, f)) return;
                }
            }
        });
    }


    for (auto& t : threads) if(t.joinable()) t.join();

    d = found.load();
    if (d == 0) d = n;

    factor(d, res);
    factor(n / d, res);
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    u64 n;
    if (cin >> n) {
        vector<u64> f;
        factor(n, f);
        sort(f.begin(), f.end());
        for (u64 x : f) cout << x << " ";
    }
    return 0;
}
