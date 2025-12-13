#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <thread>

using namespace std;

vector<vector<double>> read() {
    size_t r, c, a, b, x, y, z, p;
    if (!(cin >> r >> c >> a >> b >> x >> y >> z >> p)) return {};

    vector<vector<size_t>> m(r, vector<size_t>(c, b % p));
    m[0][0] = a % p;

    for (size_t i = 0; i < r; ++i) {
        for (size_t j = 0; j < c; ++j) {
            if (i && j) m[i][j] = (m[i][j] + m[i - 1][j - 1] * x) % p;
            if (i)      m[i][j] = (m[i][j] + m[i - 1][j] * y) % p;
            if (j)      m[i][j] = (m[i][j] + m[i][j - 1] * z) % p;
        }
    }

    size_t max_val = 0;
    for (const auto& row : m)
        for (auto v : row) max_val = max(max_val, v);

        double div = max_val ? (double)max_val : 1.0;
    vector<vector<double>> res(r, vector<double>(c));
    for (size_t i = 0; i < r; ++i)
        for (size_t j = 0; j < c; ++j)
            res[i][j] = m[i][j] / div;
    return res;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    auto A = read();
    auto B = read();

    if (A.empty() || B.empty() || A[0].size() != B.size()) {
        cerr << "Wrong matrices";
        return 1;
    }

    size_t n = A.size(), k_dim = B.size(), m = B[0].size();
    vector<vector<double>> C(n, vector<double>(m));
    vector<vector<double>> BT(m, vector<double>(k_dim));

    for (size_t i = 0; i < k_dim; ++i)
        for (size_t j = 0; j < m; ++j)
            BT[j][i] = B[i][j];

    int t_cnt = thread::hardware_concurrency();
    if (!t_cnt) t_cnt = 4;

    vector<jthread> pool;
    for (int t = 0; t < t_cnt; ++t) {
        pool.emplace_back([&, t] {
            for (size_t i = t; i < n; i += t_cnt) {
                for (size_t j = 0; j < m; ++j) {
                    double sum = 0;
                    for (size_t k = 0; k < k_dim; ++k)
                        sum += A[i][k] * BT[j][k];
                    C[i][j] = sum;
                }
            }
        });
    }
    for (auto& t : pool) if(t.joinable()) t.join();

    cout << n << ' ' << m << "\n" << fixed << setprecision(12);
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < m; ++j)
            cout << C[i][j] << (j == m - 1 ? "" : " ");
        cout << "\n";
    }
    return 0;
}
