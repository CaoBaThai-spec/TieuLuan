#include <iostream>
#include <cstdint>

using namespace std;

uint64_t mulMod(uint64_t a, uint64_t b, uint64_t mod) {
#ifdef __SIZEOF_INT128__
    return (unsigned __int128)a * b % mod;
#else
    uint64_t res = 0;
    a %= mod;
    while (b > 0) {
        if (b & 1) {
            res = (res >= mod - a) ? (res - (mod - a)) : (res + a);
        }
        a = (a >= mod - a) ? (a - (mod - a)) : (a + a);
        b >>= 1;
    }
    return res;
#endif
}

uint64_t powMod(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) {
            res = mulMod(res, base, mod);
        }
        base = mulMod(base, base, mod);
        exp >>= 1;
    }
    return res;
}

bool isPrime(uint64_t n) {
    // 1. Xử lý các trường hợp cơ bản
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false; // Số chẵn > 2 chắc chắn là hợp số

    // 2. Phân tích n - 1 = d * 2^s
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1; // Chia d cho 2
        s++;     // Đếm số mũ s
    }

    // 3. Danh sách cơ sở tất định cho mọi số uint64_t
    static const uint64_t bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

    // 4. Kiểm tra các cơ sở (bases)
    for (uint64_t a : bases) {
        if (n <= a) break; // Nếu cơ sở >= n thì dừng kiểm tra cơ sở này

        uint64_t x = powMod(a, d, n);
        if (x == 1 || x == n - 1) continue;

        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mulMod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false; // Tìm thấy chứng cứ là hợp số
    }

    return true; // Vượt qua tất cả kiểm tra -> là số nguyên tố
}

int main() {
    int t;
    cout << "Nhap so luong test t: ";
    if (cin >> t) {
        while (t--) {
            uint64_t n;
            cout << "Nhap n: ";
            cin >> n;
            cout << (isPrime(n) ? "YES\n" : "NO\n");
        }
    }

    return 0;
}