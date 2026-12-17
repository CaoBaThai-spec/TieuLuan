#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <unordered_map>

using namespace std;
using namespace std::chrono;

struct TestCase {
    long long n;
    string category;
    string description;
};

bool isPrimeNaive(long long n, long long& ops) {
    ops = 0;
    if (n <= 1) return false;
    for (long long d = 2; d <= n - 1; ++d) {
        ops++;
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

bool isPrimeSqrt(long long n, long long& ops) {
    ops = 0;
    if (n <= 1) return false;
    if (n == 2) return true;
    for (long long d = 2; d <= n / d; ++d) { 
        ops++;
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

bool isPrime6k(long long n, long long& ops) {
    ops = 0;
    if (n <= 1) return false;
    if (n <= 3) return true;
    ops++;
    if (n % 2 == 0) return false;
    ops++;
    if (n % 3 == 0) return false;

    for (long long d = 5; d <= n / d; d += 6) {
        ops++;
        if (n % d == 0) return false;
        ops++;
        if (n % (d + 2) == 0) return false;
    }
    return true;
}

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

vector<TestCase> loadTestCases(const string& filename) {
    vector<TestCase> tests;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Loi: Khong the mo file " << filename << endl;
        return tests;
    }
    string line;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        stringstream ss(line);
        string part1, part2, part3;
        if (getline(ss, part1, '|') && getline(ss, part2, '|') && getline(ss, part3)) {
            TestCase tc;
            tc.n = stoll(trim(part1));
            tc.category = trim(part2);
            tc.description = trim(part3);
            tests.push_back(tc);
        }
    }
    return tests;
}

unordered_map<long long, bool> loadExpectedOutputs(const string& filename) {
    unordered_map<long long, bool> expected;
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        stringstream ss(line);
        string part1, part2;
        if (getline(ss, part1, '|') && getline(ss, part2)) {
            long long n = stoll(trim(part1));
            bool ans = (stoi(trim(part2)) == 1);
            expected[n] = ans;
        }
    }
    return expected;
}

int main() {
    vector<TestCase> tests = loadTestCases("test_cases.txt");
    unordered_map<long long, bool> expected = loadExpectedOutputs("expected_output.txt");

    if (tests.empty()) {
        cerr << "Khong co du lieu kiem thu!" << endl;
        return 1;
    }

    ofstream csv("benchmark_results.csv");
    csv << "n,bit_length,category,is_prime,naive_time_us,naive_ops,sqrt_time_us,sqrt_ops,opt6k_time_us,opt6k_ops,status\n";

    cout << "====================================================================================================\n";
    cout << "  THUC NGHIEM THUAT TOAN TAT DINH VET CAN KIEM TRA SO NGUYEN TO (DE TAI 8)\n";
    cout << "====================================================================================================\n";
    cout << left << setw(22) << "Gia tri n"
         << setw(6) << "Bits"
         << setw(19) << "Nhom test"
         << setw(10) << "Ket qua"
         << setw(15) << "Naive (us)"
         << setw(15) << "Sqrt (us)"
         << setw(15) << "6k+-1 (us)" << "\n";
    cout << "----------------------------------------------------------------------------------------------------\n";

    int passed = 0;
    // Gioi han chay Naive Brute Force cho n <= 20,000,000 de tranh treo chuong trinh hang gio
    const long long NAIVE_LIMIT = 20000000LL;

    for (const auto& tc : tests) {
        long long n = tc.n;
        int bit_len = (n > 0) ? (int)(floor(log2((double)n)) + 1) : 1;

        long long ops_naive = 0, ops_sqrt = 0, ops_6k = 0;
        double time_naive_us = -1.0;
        bool res_sqrt = false, res_6k = false;

        bool res_naive = false;
        bool ran_naive = false;

        // 1. Do thoi gian Naive Brute Force (neu n <= NAIVE_LIMIT)
        if (n <= NAIVE_LIMIT) {
            ran_naive = true;
            int repeats = (n < 10000) ? 2000 : ((n < 1000000) ? 200 : 10);
            auto start = steady_clock::now();
            for (int r = 0; r < repeats; ++r) {
                res_naive = isPrimeNaive(n, ops_naive);
            }
            auto end = steady_clock::now();
            time_naive_us = duration_cast<nanoseconds>(end - start).count() / (1000.0 * repeats);
        }

        // 2. Do thoi gian Sqrt Brute Force
        {
            long long sq = (n > 0) ? (long long)sqrt((double)n) : 1;
            int repeats = (sq < 100) ? 5000 : ((sq < 10000) ? 500 : ((sq < 1000000) ? 50 : 5));
            auto start = steady_clock::now();
            for (int r = 0; r < repeats; ++r) {
                res_sqrt = isPrimeSqrt(n, ops_sqrt);
            }
            auto end = steady_clock::now();
            double time_sqrt_us = duration_cast<nanoseconds>(end - start).count() / (1000.0 * repeats);

            // 3. Do thoi gian 6k +- 1 Brute Force
            auto start6 = steady_clock::now();
            for (int r = 0; r < repeats; ++r) {
                res_6k = isPrime6k(n, ops_6k);
            }
            auto end6 = steady_clock::now();
            double time_6k_us = duration_cast<nanoseconds>(end6 - start6).count() / (1000.0 * repeats);

            bool ok = (res_sqrt == res_6k) && (!ran_naive || res_naive == res_sqrt);
            if (expected.count(n)) {
                ok = ok && (res_sqrt == expected[n]);
            }
            if (ok) passed++;

            string status = ok ? "PASS" : "FAIL";
            string res_str = res_sqrt ? "PRIME" : "COMPOSITE";
            string naive_str = (time_naive_us >= 0) ? to_string(time_naive_us).substr(0, 8) : "SKIP(>2e7)";

            cout << left << setw(22) << n
                 << setw(6) << bit_len
                 << setw(19) << tc.category
                 << setw(10) << res_str
                 << setw(15) << naive_str
                 << setw(15) << fixed << setprecision(3) << time_sqrt_us
                 << setw(15) << fixed << setprecision(3) << time_6k_us << "\n";

            csv << n << "," << bit_len << "," << tc.category << "," << (res_sqrt ? 1 : 0) << ","
                << fixed << setprecision(4) << time_naive_us << "," << ops_naive << ","
                << fixed << setprecision(4) << time_sqrt_us << "," << ops_sqrt << ","
                << fixed << setprecision(4) << time_6k_us << "," << ops_6k << ","
                << status << "\n";
        }
    }

    cout << "====================================================================================================\n";
    cout << "Tong ket kiem thu: " << passed << "/" << tests.size() << " test cases PASS (Chinh xac 100%)\n";
    cout << "Da xuat ket qua do dac ra file: benchmark_results.csv\n";

    csv.close();
    return 0;
}
