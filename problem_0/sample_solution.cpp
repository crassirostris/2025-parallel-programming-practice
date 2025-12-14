#include <iostream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <thread>
#include <shared_mutex>


std::istream& operator>>(std::istream& in, __int128& value) {
    std::string s;
    in >> s;
    value = 0;
    bool negative = false;
    size_t i = 0;
    if (s[0] == '-') {
        negative = true;
        i = 1;
    }
    for (; i < s.size(); ++i) {
        value = value * 10 + (s[i] - '0');
    }
    if (negative) value = -value;
    return in;
}

std::ostream& operator<<(std::ostream& out, __int128 value) {
    if (value == 0) {
        out << '0';
        return out;
    }
    std::string s;
    bool negative = false;
    if (value < 0) {
        negative = true;
        value = -value;
    }
    while (value > 0) {
        s += '0' + static_cast<int>(value % 10);
        value /= 10;
    }
    if (negative) s += '-';
    std::reverse(s.begin(), s.end());
    out << s;
    return out;
}

std::vector<__int128> factors;
std::shared_mutex m;
__int128 n;

void factorize_step_n(__int128 step, __int128 start) {
    for (__int128 p = start; p <= n / p; p+=step) {
        while (n % p == 0) {
            std::unique_lock write_lock(m);
            factors.push_back(p);
            n /= p;
        }
    }
}

int main() {
    std::cin >> n;
    if (n <= 1) {
        return 0;
    }

    uint threads_count = std::thread::hardware_concurrency();
    if (threads_count == 0) threads_count = 1;
    std::vector<std::thread> threads(threads_count);

    for (__int128 p = 0; p < threads_count; ++p) {
        threads[p] = std::thread(factorize_step_n, threads_count, p+2);
    }
    for (__int128 p = 0; p < threads_count; ++p) {
        threads[p].join();
    }
    if (n > 1) {
        factors.push_back(n);
    }

    for (const auto& factor : factors) {
        std::cout << factor << ' ';
    }
    std::cout << '\n';

    return 0;
}