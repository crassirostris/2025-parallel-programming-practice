#include <iostream>
#include <vector>
#include <algorithm>
#include <thread>
#include <cmath>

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


using namespace std;

void merge(vector<size_t>& arr, size_t left, size_t mid, size_t right, vector<size_t>& temp) {
    size_t i = left, j = mid, k = left;

    while (i < mid && j < right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i < mid) temp[k++] = arr[i++];
    while (j < right) temp[k++] = arr[j++];

    for (size_t idx = left; idx < right; idx++) {
        arr[idx] = temp[idx];
    }
}

void merge_sort_sequential(vector<size_t>& arr, size_t left, size_t right, vector<size_t>& temp) {
    if (right - left <= 1) return;

    size_t mid = left + (right - left) / 2;
    merge_sort_sequential(arr, left, mid, temp);
    merge_sort_sequential(arr, mid, right, temp);
    merge(arr, left, mid, right, temp);
}

void sort_chunk(vector<size_t>& arr, size_t start, size_t end) {
    sort(arr.begin() + start, arr.begin() + end);
}

void parallel_sort(vector<size_t>& arr, size_t num_threads) {
    size_t n = arr.size();

    if (n <= 1 || num_threads <= 1) {
        sort(arr.begin(), arr.end());
        return;
    }

    // limit of threads to a reasonable number
    num_threads = min(num_threads, n);
    num_threads = 1 << static_cast<size_t>(log2(num_threads));

    vector<thread> threads;
    threads.reserve(num_threads);

    size_t chunk_size = (n + num_threads - 1) / num_threads;

    // sort chunks in parallel
    for (size_t t = 0; t < num_threads; ++t) {
        size_t start = t * chunk_size;
        size_t end = min(start + chunk_size, n);

        if (start < end) {
            threads.emplace_back(sort_chunk, ref(arr), start, end);
        }
    }

    for (auto& thr : threads) {
        thr.join();
    }


    vector<size_t> temp(n);

    for (size_t merge_size = chunk_size; merge_size < n; merge_size *= 2) {
        for (size_t left = 0; left < n; left += 2 * merge_size) {
            size_t mid = min(left + merge_size, n);
            size_t right = min(left + 2 * merge_size, n);

            if (mid < right) {
                merge(arr, left, mid, right, temp);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto array = read_array();

    size_t num_threads = thread::hardware_concurrency();
    if (num_threads == 0) num_threads = 32;

    parallel_sort(array, num_threads);

    size_t k;
    cin >> k;
    for (size_t i = k - 1; i < array.size(); i += k) {
        cout << array[i] << ' ';
    }
    cout << "\n";

    return 0;
}