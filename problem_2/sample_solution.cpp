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

void worker_sort (std::vector<size_t>::iterator begin, std::vector<size_t>::iterator end) {
    std::sort(begin, end);
}

void worker_merge (std::vector<size_t>::iterator begin,
    std::vector<size_t>::iterator middle,
    std::vector<size_t>::iterator end) {
    // it is possible to implemet this using binary search to include more parallelism;
    // however, I have little time to implement it as I have to prepare for exams
    std::inplace_merge(begin, middle, end);
}

auto array = read_array();

int main() {
    uint threads_count = std::thread::hardware_concurrency();
    if (threads_count == 0) threads_count = 1;
    if (threads_count & (threads_count - 1)) {
        uint x = 1;
        while (x < threads_count) x <<= 1;
        threads_count = x;
    }
    std::vector<std::thread> threads(threads_count);

    for (size_t p = 0; p < threads_count; ++p) {
        if (p == threads_count - 1) {
            threads[p] = std::thread(worker_sort,
                array.begin() + p * array.size() / threads_count,
                array.end());
        } else {
            threads[p] = std::thread(worker_sort,
                array.begin() + p * array.size() / threads_count,
                array.begin() + (p + 1) * array.size() / threads_count);
        }
    }
    for (uint p = 0; p < threads_count; ++p) {
        threads[p].join();
    }

    while (threads_count > 1) {
        for (size_t p = 0; p < threads_count; p+=2) {
            if (p == threads_count - 1) {
                threads[p/2] = std::thread(worker_merge,
                    array.begin() + p * array.size() / threads_count,
                    array.begin() + (p + 1) * array.size() / threads_count,
                    array.end());
            } else {
                threads[p/2] = std::thread(worker_merge,
                    array.begin() + p * array.size() / threads_count,
                    array.begin() + (p + 1) * array.size() / threads_count,
                    array.begin() + (p + 2) * array.size() / threads_count);
            }
        }
        threads_count /= 2;
        for (uint p = 0; p < threads_count; ++p) {
            if (threads[p].joinable()) threads[p].join();
        }
    }

    size_t k;
    std::cin >> k;
    for (size_t i = k - 1; i < array.size(); i += k) {
        std::cout << array[i] << ' ';
    }
    std::cout << "\n";

    return 0;
}