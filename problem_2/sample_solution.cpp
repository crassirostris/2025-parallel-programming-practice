#include <iostream>
#include <vector>
#include <algorithm>
#include <thread>
#include <iterator>

using namespace std;

vector<size_t> read() {
    size_t n, a, b, p;
    if (!(cin >> n >> a >> b >> p)) return {};
    vector<size_t> v(n);
    if (n) {
        v[0] = a % p;
        for (size_t i = 1; i < n; ++i)
            v[i] = (v[i - 1] * a + b) % p;
    }
    return v;
}

void psort(auto l, auto r, int t) {
    auto len = distance(l, r);
    if (len < 10000 || t <= 1) {
        sort(l, r);
        return;
    }
    auto m = l + len / 2;
    jthread w([=] { psort(l, m, t / 2); });
    psort(m, r, t - t / 2);
    if (w.joinable()) w.join();
    inplace_merge(l, m, r);
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    auto v = read();

    int t = thread::hardware_concurrency();
    if (!t) t = 4;

    if (!v.empty()) psort(v.begin(), v.end(), t);

    size_t k;
    if (cin >> k) {
        bool f = 1;
        for (size_t i = k - 1; i < v.size(); i += k) {
            if (!f) cout << ' ';
            cout << v[i];
            f = 0;
        }
        cout << "\n";
    }
    return 0;
}
