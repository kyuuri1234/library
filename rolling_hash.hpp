#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

// mod 2^61 - 1 ローリングハッシュ（実行時ランダム基数）
// 構築 O(N), 区間ハッシュ取得 O(1), LCP O(log N)
class rolling_hash {
   public:
    using u64 = uint64_t;
    using u128 = __uint128_t;
    static constexpr u64 MOD = (1ULL << 61) - 1;

   private:
    static u64 mul(u64 a, u64 b) {
        u128 t = (u128)a * b;
        u64 res = (u64)(t >> 61) + (u64)(t & MOD);
        if (res >= MOD) res -= MOD;
        return res;
    }

    static u64 generate_base() {
        static const u64 base = []() {
            std::mt19937_64 rng(
                std::chrono::steady_clock::now().time_since_epoch().count());
            std::uniform_int_distribution<u64> dist(10007ULL, MOD - 2);
            return dist(rng);
        }();
        return base;
    }

    static void ensure_pow(std::size_t n) {
        auto& pw = pow_table();
        u64 b = generate_base();
        while (pw.size() <= n) pw.push_back(mul(pw.back(), b));
    }

    static std::vector<u64>& pow_table() {
        static std::vector<u64> pw = {1};
        return pw;
    }

    std::vector<u64> hashed;

   public:
    rolling_hash() : hashed(1, 0) {}

    explicit rolling_hash(const std::string& s) : hashed(s.size() + 1, 0) {
        u64 b = generate_base();
        ensure_pow(s.size());
        for (std::size_t i = 0; i < s.size(); i++) {
            hashed[i + 1] = mul(hashed[i], b) + (u64)(unsigned char)s[i] + 1;
            if (hashed[i + 1] >= MOD) hashed[i + 1] -= MOD;
        }
    }

    template <typename T>
    explicit rolling_hash(const std::vector<T>& v) : hashed(v.size() + 1, 0) {
        u64 b = generate_base();
        ensure_pow(v.size());
        for (std::size_t i = 0; i < v.size(); i++) {
            u64 x = (u64)v[i] % MOD;
            hashed[i + 1] = mul(hashed[i], b) + x + 1;
            if (hashed[i + 1] >= MOD) hashed[i + 1] -= MOD;
        }
    }

    int size() const { return (int)hashed.size() - 1; }

    // 半開区間 [l, r) のハッシュ値 O(1)
    u64 get(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        u64 sub = mul(hashed[l], pow_table()[r - l]);
        return hashed[r] >= sub ? hashed[r] - sub : hashed[r] + MOD - sub;
    }

    // ハッシュ h1 と長さ len2 のハッシュ h2 を連結したハッシュ値 O(1)
    static u64 concat(u64 h1, u64 h2, int len2) {
        assert(len2 >= 0);
        ensure_pow((std::size_t)len2);
        u64 res = mul(h1, pow_table()[len2]) + h2;
        if (res >= MOD) res -= MOD;
        return res;
    }

    // 同一オブジェクト内の [l1, r1) と [l2, r2) の最長共通接頭辞長 O(log N)
    int lcp(int l1, int r1, int l2, int r2) const {
        return lcp(*this, l1, r1, *this, l2, r2);
    }

    // 2つの rolling_hash 間の最長共通接頭辞長 O(log N)
    static int lcp(const rolling_hash& rh1, int l1, int r1,
                   const rolling_hash& rh2, int l2, int r2) {
        int len = std::min(r1 - l1, r2 - l2);
        int ok = 0, ng = len + 1;
        while (ng - ok > 1) {
            int mid = (ok + ng) / 2;
            if (rh1.get(l1, l1 + mid) == rh2.get(l2, l2 + mid)) {
                ok = mid;
            } else {
                ng = mid;
            }
        }
        return ok;
    }
};
