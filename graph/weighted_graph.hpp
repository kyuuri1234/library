#pragma once
#include <algorithm>
#include <cassert>
#include <deque>
#include <functional>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

#include "edge.hpp"

// 重み付きグラフ（0-indexed）
// デフォルトで無向グラフ、有向かどうかは引数で指定
class weighted_graph {
    using ll = long long;
    static constexpr ll INF = 1e18;
    using vi = std::vector<int>;
    using vll = std::vector<ll>;
    using Edges = std::vector<std::vector<edge>>;
    Edges edges;
    int n;
    bool isDirected;

   public:
    weighted_graph(int n, bool isDirected)
        : edges(Edges(n)), n(n), isDirected(isDirected) {}
    explicit weighted_graph(int n) : edges(Edges(n)), n(n), isDirected(false) {}

    void add_edge(int u, int v, ll weight) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges[u].push_back(edge(v, weight));
        if (!isDirected) edges[v].push_back(edge(u, weight));
    }

    int get_n() const { return n; }

    // 単一始点ダイクストラ法（非負辺）
    // @param start 探索始点
    // @return {dist, prev}
    std::pair<vll, vi> dijkstra(int start) const {
        return dijkstra(std::vector<int>{start});
    }

    // 多始点ダイクストラ法（非負辺）
    std::pair<vll, vi> dijkstra(const std::vector<int>& starts) const {
        using pli = std::pair<ll, int>;
        vll dist(n, INF);
        vi prev(n, -1);
        std::priority_queue<pli, std::vector<pli>, std::greater<pli>> pq;
        for (int s : starts) {
            assert(0 <= s && s < n);
            if (dist[s] > 0) {
                dist[s] = 0;
                pq.push({0, s});
            }
        }
        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();
            if (d > dist[v]) continue;
            for (const auto& [next, w] : edges[v]) {
                ll nc = w + d;
                if (nc < dist[next]) {
                    dist[next] = nc;
                    prev[next] = v;
                    pq.push({nc, next});
                }
            }
        }
        return {dist, prev};
    }

    // 単一始点 01-BFS（辺の重みは 0 または 1 のみ）
    std::pair<vll, vi> bfs01(int start) const {
        return bfs01(std::vector<int>{start});
    }

    // 多始点 01-BFS（辺の重みは 0 または 1 のみ）
    std::pair<vll, vi> bfs01(const std::vector<int>& starts) const {
        vll dist(n, INF);
        vi prev(n, -1);
        std::deque<int> dq;
        for (int s : starts) {
            assert(0 <= s && s < n);
            if (dist[s] > 0) {
                dist[s] = 0;
                dq.push_front(s);
            }
        }
        while (!dq.empty()) {
            int v = dq.front();
            dq.pop_front();
            for (const auto& [next, w] : edges[v]) {
                assert(w == 0 || w == 1);
                ll nc = dist[v] + w;
                if (nc < dist[next]) {
                    dist[next] = nc;
                    prev[next] = v;
                    if (w == 0) {
                        dq.push_front(next);
                    } else {
                        dq.push_back(next);
                    }
                }
            }
        }
        return {dist, prev};
    }

    // prev配列からstart→goalの経路を復元する
    // @param prev dijkstra / bfs01 / bellman_ford で得たprev配列
    // @param goal 終点
    // @return startからgoalまでの頂点列（到達不可の場合、先頭がstartにならない）
    vi restore_path(const vi& prev, int goal) const {
        vi path;
        for (int v = goal; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        std::reverse(path.begin(), path.end());
        return path;
    }

    using vlxl = std::vector<std::vector<ll>>;
    vlxl floyd_warshall() const {
        vlxl ret(n, vll(n, INF));
        for (int i = 0; i < n; i++) {
            ret[i][i] = 0;
            for (const auto& e : edges[i]) {
                ret[i][e.to] = std::min(ret[i][e.to], e.weight);
            }
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                if (ret[i][k] == INF) continue;
                for (int j = 0; j < n; j++) {
                    if (ret[k][j] == INF) continue;
                    if (ret[i][j] > ret[i][k] + ret[k][j]) {
                        ret[i][j] = ret[i][k] + ret[k][j];
                    }
                }
            }
        }
        return ret;
    }

    // Bellman-Ford法（負の重みに対応、負閉路検出可能）
    // @param start 探索始点
    // @return {dist, prev, has_negative_cycle} のタプル
    //         has_negative_cycleがtrueの場合、distの値は信頼できない
    std::tuple<vll, vi, bool> bellman_ford(int start) const {
        assert(0 <= start && start < n);
        vll dist(n, INF);
        vi prev(n, -1);
        dist[start] = 0;

        for (int i = 0; i < n - 1; i++) {
            bool updated = false;
            for (int u = 0; u < n; u++) {
                if (dist[u] == INF) continue;
                for (const auto& [v, w] : edges[u]) {
                    if (dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        prev[v] = u;
                        updated = true;
                    }
                }
            }
            if (!updated) break;
        }

        bool has_negative_cycle = false;
        for (int u = 0; u < n; u++) {
            if (dist[u] == INF) continue;
            for (const auto& [v, w] : edges[u]) {
                if (dist[u] + w < dist[v]) {
                    has_negative_cycle = true;
                    break;
                }
            }
            if (has_negative_cycle) break;
        }

        return {dist, prev, has_negative_cycle};
    }
};
