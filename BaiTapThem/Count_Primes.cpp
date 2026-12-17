#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    int countPrimes(int n) {
        if (n <= 2) return 0;

        vector<bool> isPrime(n, true);
        isPrime[0] = false;
        isPrime[1] = false;

        // Sang nguyen to Eratosthenes
        for (int i = 2; i * i < n; ++i) {
            if (isPrime[i]) {
                for (int j = i * i; j < n; j += i) {
                    isPrime[j] = false;
                }
            }
        }

        int count = 0;
        for (int i = 2; i < n; ++i) {
            if (isPrime[i]) {
                ++count;
            }
        }

        return count;
    }
};

int main() {
    int n;
    cout << "Nhap n: ";
    if (cin >> n) {
        Solution sol;
        cout << "So luong so nguyen to nho hon " << n << " la: " << sol.countPrimes(n) << endl;
    }
    return 0;
}