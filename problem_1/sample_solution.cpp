#include <iostream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <iomanip>
#include <thread>


std::vector<std::vector<double>> read_matrix() {
    size_t rows, cols;
    std::cin >> rows >> cols;

    size_t a, b, x, y, z, p;
    std::cin >> a >> b >> x >> y >> z >> p;
    std::vector<std::vector<size_t>> intermediate(rows, std::vector<size_t>(cols, b % p));
    intermediate[0][0] = a % p;
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            if (i > 0 && j > 0) {
                intermediate[i][j] = (intermediate[i][j] + intermediate[i - 1][j - 1] * x) % p;
            }
            if (i > 0) {
                intermediate[i][j] = (intermediate[i][j] + intermediate[i - 1][j] * y) % p;
            }
            if (j > 0) {
                intermediate[i][j] = (intermediate[i][j] + intermediate[i][j - 1] * z) % p;
            }
        }
    }
    size_t max_value = 0;
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            max_value = std::max(max_value, intermediate[i][j]);
        }
    }

    std::vector<std::vector<double>> result(rows, std::vector<double>(cols));
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            result[i][j] = static_cast<double>(intermediate[i][j]) / static_cast<double>(max_value);
        }
    }

    return result;
}

std::vector<std::vector<double>> left;
std::vector<std::vector<double>> right;
std::vector<std::vector<double>> result;
size_t left_rows, left_cols, right_cols;

void worker(int step_i, int step_j, int start_i, int start_j) {
    for (int i = start_i; i < left_rows; i += step_i) {
        for (int j = start_j; j < right_cols; j += step_j) {
            double sum = 0.0;
            for (int k = 0; k < left_cols; ++k) {
                sum += left[i][k] * right[k][j];
            }
            result[i][j] = sum;
        }
    }
}

int main() {
    left = read_matrix();
    right = read_matrix();
    left_rows = left.size();
    left_cols = left[0].size();
    right_cols = right[0].size();

    if (left.empty() || right.empty() || left[0].size() != right.size()) {
        std::cerr << "Wrong matrices";
        return 1;
    }

    // result = {left_rows, std::vector<double>(right_cols, 0.0)};
    result = std::vector<std::vector<double>>(
        left_rows,
        std::vector<double>(right_cols, 0.0)
    );
    // for (int i = 0; i < left_rows; ++i) {
    //     result[i] = std::vector<double>(right_cols);
    // }

    uint threads_count = std::thread::hardware_concurrency();
    threads_count = 20;
    if (threads_count == 0) threads_count = 1;
    std::vector<std::thread> threads(threads_count);

    for (uint p = 0; p < threads_count; ++p) {
        if (left_rows > right_cols)
            threads[p] = std::thread(worker, threads_count, 1, p, 0);
        else
            threads[p] = std::thread(worker, 1, threads_count, 0, p);
    }
    for (uint p = 0; p < threads_count; ++p) {
        if (threads[p].joinable()) threads[p].join();
    }

    std::cout << left_rows << ' ' << right_cols << "\n";
    for (int i = 0; i < left_rows; ++i) {
        for (int j = 0; j < right_cols; ++j) {
            // I lost an hour trying to understand the real of a test fail,
            // and it's all because of small precision, thank you👍
            std::cout << std::setprecision(17) << result[i][j] << ' ';
        }
        std::cout << "\n";
    }

    return 0;
}