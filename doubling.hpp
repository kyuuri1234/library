#pragma once
#include <cassert>
#include <utility>
#include <vector>

// ダブリング（Functional Graph 上の k ステップ移動、0-indexed）
// 構築 O(N log K), クエリ O(log K)
class doubling {
   private:
    int n;
    int log_k;
    std::vector<std::vector<int>> nxt;

   public:
    // to[v]: 頂点 v の 1 ステップ先の頂点（行き先なしなら -1）
    // max_k: 想定する最大移動回数
    doubling(const std::vector<int>& to, long long max_k)
        : n((int)to.size()), log_k(1) {
        assert(max_k >= 0);
        while ((1LL << log_k) <= max_k) log_k++;
        nxt.assign(log_k, std::vector<int>(n, -1));
        nxt[0] = to;
        for (int d = 0; d + 1 < log_k; d++) {
            for (int v = 0; v < n; v++) {
                int mid = nxt[d][v];
                if (mid != -1) nxt[d + 1][v] = nxt[d][mid];
            }
        }
    }

    // 頂点 v から k ステップ移動した先の頂点（行き先がなければ -1）
    int move(int v, long long k) const {
        assert(0 <= v && v < n && k >= 0);
        for (int d = 0; d < log_k && v != -1; d++) {
            if ((k >> d) & 1LL) v = nxt[d][v];
        }
        return v;
    }
};

// モノイド積付きダブリング（k ステップ移動しながら辺/頂点の重みを集約）
// op は結合律を満たす二項演算、e は単位元
template <class S, S (*op)(S, S), S (*e)()>
class doubling_monoid {
   private:
    int n;
    int log_k;
    std::vector<std::vector<int>> nxt;
    std::vector<std::vector<S>> val;

   public:
    // to[v]: 1 ステップ先（-1 なら停止）、w[v]: v -> to[v] の1ステップ重み
    doubling_monoid(const std::vector<int>& to, const std::vector<S>& w,
                    long long max_k)
        : n((int)to.size()), log_k(1) {
        assert((int)w.size() == n && max_k >= 0);
        while ((1LL << log_k) <= max_k) log_k++;
        nxt.assign(log_k, std::vector<int>(n, -1));
        val.assign(log_k, std::vector<S>(n, e()));
        nxt[0] = to;
        val[0] = w;
        for (int d = 0; d + 1 < log_k; d++) {
            for (int v = 0; v < n; v++) {
                int mid = nxt[d][v];
                if (mid != -1) {
                    nxt[d + 1][v] = nxt[d][mid];
                    val[d + 1][v] = op(val[d][v], val[d][mid]);
                }
            }
        }
    }

    // 頂点 v から k ステップ移動した {到達頂点, 重みの総積}
    std::pair<int, S> prod(int v, long long k) const {
        assert(0 <= v && v < n && k >= 0);
        S acc = e();
        for (int d = 0; d < log_k && v != -1; d++) {
            if ((k >> d) & 1LL) {
                acc = op(acc, val[d][v]);
                v = nxt[d][v];
            }
        }
        return {v, acc};
    }
};
