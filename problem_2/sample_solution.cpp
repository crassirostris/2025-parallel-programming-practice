#include <iostream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <iomanip>
#include <thread>


std::vector<size_t> read_array() {
    size_t length, a, b, p;
    std::cin >> length >> a >> b >> p;
    std::vector<size_t> result(length);
    result[0] = a % p;
    for (size_t i = 1; i < result.size(); ++i) {
        result[i] = (result[i - 1] * a + b) % p;
    }
    return result;
}

std::vector<size_t> array;
std::vector<size_t> copy_array;
int thread_cnt = std::thread::hardware_concurrency();

int main() {
    array = read_array();
    //for (auto x : array) std::cout << x << " ";
    std::cout << std::endl;
    int n = array.size();
    copy_array.resize(n);
    std::vector<std::thread> threads;

    int b = n / thread_cnt + 1;
    for (int i = 0; i < thread_cnt; i ++) {
        int l = i * b;
        int r = std::min(n, l + b);
        if (l >= r) continue;
        threads.emplace_back([l, r]() {
            std::sort(array.begin() + l, array.begin() + r);
        });
    }

    for (auto& th : threads) th.join();

    while (b < n) {
        threads.clear();
        for (int t = 0; t < thread_cnt; ++t) {
            threads.emplace_back([&, t, b, n]() {
                for (int i = t * 2 * b; i < n; i += thread_cnt * 2 * b) {
                    int l = i;
                    int m = std::min(n, i + b);
                    int r = std::min(n, i + 2 * b);
                    if (m >= r) {
                        std::copy(array.begin() + l, array.begin() + r, copy_array.begin() + l);
                    } else {
                        std::merge(array.begin() + l, array.begin() + m,
                                   array.begin() + m, array.begin() + r,
                                   copy_array.begin() + l);
                    }
                }
            });
        }

        for (auto& th : threads) th.join();
        array.swap(copy_array);
        b *= 2;
    }


    size_t k;
    std::cin >> k;
    for (size_t i = k - 1; i < array.size(); i += k) {
        std::cout << array[i] << ' ';
    }
    std::cout << "\n";

    return 0;
}

/*
void worker(int l, int m, int r, int start) {
for (int i = l + start;i < m;i += thread_cnt) {
int pos = i - l + std::upper_bound(array.begin() + m, array.begin() + r, array[i]) - array.begin() - m;
copy_array[pos + l] = array[i];
}
for (int i = m + start;i < r;i += thread_cnt) {
int pos = i - m + std::lower_bound(array.begin() + l, array.begin() + m, array[i]) - array.begin() - l;
copy_array[pos + l] = array[i];
}
}

void merge_sort(int l, int r) {
if (l + 1 == r) return;

int m = (l + r) / 2;
merge_sort(l, m);
merge_sort(m, r);

std::vector<std::thread> threads(thread_cnt);
for (int i = 0; i < thread_cnt; i ++) {
threads[i] = std::thread(worker, l, m, r, i);
}

for (int i = 0; i < thread_cnt; i ++) {
threads[i].join();
}

for (int i = l;i < r; i ++) {
array[i] = copy_array[i];
}
}
*/