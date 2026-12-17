#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 線形篩・高速素因数分解・約数列挙
struct sieve {
    int n;
    std::vector<int> spf;     // 最小素因数 (Smallest Prime Factor)
    std::vector<int> primes;  // n 以下の素数一覧

    explicit sieve(int n = 1) : n(n), spf(n + 1, 0) {
        assert(n >= 0);
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || 1LL * i * p > n) break;
                spf[i * p] = p;
            }
        }
    }

    bool is_prime(int x) const {
        assert(x <= n);
        return x >= 2 && spf[x] == x;
    }

    // x (1 <= x <= n) の素因数分解 {素因数, 指数} を昇順で返す O(log x)
    std::vector<std::pair<int, int>> factorize(int x) const {
        assert(1 <= x && x <= n);
        std::vector<std::pair<int, int>> res;
        while (x > 1) {
            int p = spf[x], cnt = 0;
            while (x % p == 0) {
                x /= p;
                cnt++;
            }
            res.emplace_back(p, cnt);
        }
        return res;
    }

    // x (1 <= x <= n) の約数を昇順で返す
    std::vector<int> divisors(int x) const {
        std::vector<int> res = {1};
        for (auto [p, e] : factorize(x)) {
            int sz = (int)res.size();
            for (int i = 0; i < sz; i++) {
                int cur = res[i];
                for (int j = 0; j < e; j++) {
                    cur *= p;
                    res.push_back(cur);
                }
            }
        }
        std::sort(res.begin(), res.end());
        return res;
    }

    // x (1 <= x <= n^2) の単発素因数分解 O(sqrt(x) / log(sqrt(x)))
    std::vector<std::pair<long long, int>> factorize_ll(long long x) const {
        assert(x >= 1 && 1LL * n * n >= x);
        std::vector<std::pair<long long, int>> res;
        if (x <= n) {
            for (auto [p, e] : factorize((int)x)) res.emplace_back(p, e);
            return res;
        }
        for (int p : primes) {
            if (1LL * p * p > x) break;
            if (x % p == 0) {
                int cnt = 0;
                while (x % p == 0) {
                    x /= p;
                    cnt++;
                }
                res.emplace_back(p, cnt);
            }
        }
        if (x > 1) res.emplace_back(x, 1);
        return res;
    }
};
