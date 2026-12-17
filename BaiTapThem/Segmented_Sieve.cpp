#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_SQRT = 32000;
vector<int> primes;

void sieveBase() {
    vector<bool> isPrime(MAX_SQRT + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAX_SQRT; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAX_SQRT; j += i) {
                isPrime[j] = false;
            }
        }
    }
    for (int i = 2; i <= MAX_SQRT; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
}

void segmentedSieve(long long m, long long n) {
    if (n < 2 || m > n) return;
    if (m < 2) m = 2; // Đảm bảo không in ra 0 và 1

    vector<bool> isPrime(n - m + 1, true);

    for (int p : primes) {
        if (1LL * p * p > n) break;
        long long start = max(1LL * p * p, ((m + p - 1) / p) * 1LL * p);

        for (long long j = start; j <= n; j += p) {
            isPrime[j - m] = false;
        }
    }

    cout << "Cac so nguyen to trong doan [" << m << ", " << n << "]:\n";
    for (long long i = 0; i <= n - m; ++i) {
        if (isPrime[i]) {
            cout << (m + i) << '\n';
        }
    }
}

int main() {
    sieveBase();

    int t;
    cout << "Nhap so luong test t: ";
    if (cin >> t) {
        for (int tc = 0; tc < t; ++tc) {
            long long m, n;
            cout << "Nhap m va n (cach nhau bang dau cach): ";
            cin >> m >> n;
            segmentedSieve(m, n);
            if (tc < t - 1) {
                cout << '\n';
            }
        }
    }

    return 0;
}