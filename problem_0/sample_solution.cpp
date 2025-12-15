#include <iostream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <random>
#include <thread>
#include <mutex>
#include <future>
#include <cmath>
#include <initializer_list>
#include <cstdlib>

using namespace std;

typedef __int128 lInt;

lInt abs(lInt x) {
    return x < 0 ? -x : x;
}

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

mutex mtx;

lInt gcd(lInt a, lInt b){
    while(b){
        lInt t = b;
        b = a % b;
        a = t;
    }
    return a;
}

lInt pollards_rho(lInt n){
    if(n % 2 == 0) return 2;

    random_device rd;
    mt19937_64 gen(rd());
    uniform_int_distribution<long long> dis(2, 1000000);

    lInt x = dis(gen) % n;
    lInt y = x;
    lInt c = dis(gen) % (n - 1) + 1;
    lInt d = 1;

    while(d == 1){
        x = (x * x + c) % n;
        y = (y * y + c) % n;
        y = (y * y + c) % n;
        d = gcd(abs(x - y), n);
    }

    return d;
}

void factorize(lInt n, vector<lInt> & factors){
    if(n == 1) return;

    // check for small primes
    lInt small_primes[] = {2,3,5,7,11,13,17,19,23,29};
    for(lInt p : small_primes){
        if(p > n / p) break;
        while(n % p == 0){
            lock_guard<mutex> lock(mtx);
            factors.push_back(p);
            n /= p;
        }
    }

    if(n == 1) return;

    lInt d = pollards_rho(n);

    if(d == n){
        lock_guard<mutex> lock(mtx);
        factors.push_back(n);
    }else{
        thread t1([&] () {
            factorize(d, factors);
        });
        thread t2([&](){
            factorize(n / d, factors);
        });
        t1.join();
        t2.join();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    lInt n;
    std::cin >> n;

    if (n <= 1)  return 0;


    std::vector<lInt> factors;

    factorize(n, factors);

    sort(factors.begin(), factors.end());

    for (const auto& factor : factors) {
        std::cout << factor << ' ';
    }
    std::cout << '\n';

    return 0;
}