#pragma once
#include <algorithm>
#include <atcoder/modint>
#include <cassert>
#include <vector>

// 二項係数（modint 対応・自動拡張）
template <class Mint = atcoder::modint998244353>
class comb {
   private:
    std::vector<Mint> _fact, _ifact;

    void extend(int n) {
        assert(n < Mint::mod());
        if (n < (int)_fact.size()) return;
        int old_n = (int)_fact.size();
        int new_n = std::min(std::max(n + 1, old_n * 2), Mint::mod());
        _fact.resize(new_n);
        _ifact.resize(new_n);
        for (int i = old_n; i < new_n; i++) _fact[i] = _fact[i - 1] * i;
        _ifact[new_n - 1] = _fact[new_n - 1].inv();
        for (int i = new_n - 1; i > old_n; i--) _ifact[i - 1] = _ifact[i] * i;
    }

   public:
    explicit comb(int n = 0) : _fact(1, 1), _ifact(1, 1) {
        if (n > 0) extend(n);
    }

    Mint fact(int n) {
        assert(n >= 0);
        extend(n);
        return _fact[n];
    }

    Mint ifact(int n) {
        assert(n >= 0);
        extend(n);
        return _ifact[n];
    }

    Mint inv(int n) {
        assert(n > 0);
        extend(n);
        return _ifact[n] * _fact[n - 1];
    }

    // 二項係数 nCr
    Mint C(int n, int r) {
        if (r < 0 || n < r) return 0;
        extend(n);
        return _fact[n] * _ifact[r] * _ifact[n - r];
    }

    // 順列 nPr
    Mint P(int n, int r) {
        if (r < 0 || n < r) return 0;
        extend(n);
        return _fact[n] * _ifact[n - r];
    }

    // 重複組合せ nHr
    Mint H(int n, int r) {
        if (n < 0 || r < 0) return 0;
        if (n == 0 && r == 0) return 1;
        return C(n + r - 1, r);
    }
};
