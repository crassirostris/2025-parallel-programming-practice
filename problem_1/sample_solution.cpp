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
using namespace std;

typedef __int128 lInt;


vector<vector<double>> mat_left;
vector<vector<double>> mat_right;

vector<vector<double>> mat_result;

size_t left_rows;
size_t left_cols;
size_t right_cols;

unsigned int num_threads;

void worker(size_t startRow, size_t endRow){
    for(int i = startRow; i < endRow; i++) for(int j = 0; j < left_cols; j++) for(int k = 0; k < right_cols; k ++)
        mat_result[i][k] += mat_left[i][j] * mat_right[j][k];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    mat_left = read_matrix();
    mat_right = read_matrix();

    left_rows = mat_left.size();

    right_cols = mat_right[0].size();
    left_cols = mat_left[0].size();

    if (mat_left.empty() || mat_right.empty() || mat_left[0].size() != mat_right.size()) {
        std::cerr << "Wrong matrices";
        return 1;
    }



    mat_result.resize(left_rows);

    for(auto& each : mat_result) each.resize(right_cols, 0);

    // set up num of threads
    num_threads = 32;

    size_t num_rows_per_thread = (left_rows + num_threads - 1)/ num_threads;
    size_t start = 0;



    vector<thread> threads(num_threads);

    for(auto &thr : threads){
        thr = thread(worker, start, min(left_rows, start + num_rows_per_thread));
        start += num_rows_per_thread;
    }

    for(auto &thr : threads){
        thr.join();
    }

    std::cout << left_rows << ' ' << right_cols << "\n";
    for (int i = 0; i < left_rows; ++i) {
        for (int j = 0; j < right_cols; ++j) {
            std::cout << std::setprecision(12) << mat_result[i][j] << ' ';
        }
        std::cout << "\n";
    }

    return 0;
}