#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <vector>

#include "edge.hpp"
// 重み付きグラフ
// デフォルトで無向グラフ,有効かどうかは引数で指定
class weighted_graph {
    using ll = long long;
    static constexpr ll INF = 1e18;
    using vi = std::vector<int>;
    using Edges = std::vector<std::vector<edge>>;
    Edges edges;
    int n;
    bool isDirected;

   public:
    weighted_graph(int n, bool isDirected)
        : edges(Edges(n)), n(n), isDirected(isDirected) {}
    weighted_graph(int n) : edges(Edges(n)), n(n), isDirected(false) {}
    void add_edge(int u, int v, int weight) {
        edges[u].push_back(edge(v, weight));
        if (!isDirected) edges[v].push_back(edge(u, weight));
    }

    int get_n() { return n; }

    //@param start 探索始点
    //@return startからの最小距離のリスト
    using vll = std::vector<ll>;
    std::pair<vll, vi> dijkstra(int start) {
        using pli = std::pair<ll, int>;
        vll dist(n, INF);
        vi prev(n, -1);
        std::priority_queue<pli, std::vector<pli>, std::greater<pli>> pq;
        dist[start] = 0;
        pq.push({0, start});
        while (!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();
            if (d > dist[v]) continue;
            for (auto& [next, w] : edges[v]) {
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

    // prev配列からstart→goalの経路を復元する
    // @param prev dijkstraで得たprev配列
    // @param goal 終点
    // @return startからgoalまでの頂点列(到達不可ならば空のvector)
    vi restore_path(const vi& prev, int goal) {
        vi path;
        for (int v = goal; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        std::reverse(path.begin(), path.end());
        // pathの先頭がstartになっていなければ到達不可能
        return path;
    }

    using vlxl = std::vector<std::vector<ll>>;
    vlxl floyd_warshall() {
        vlxl ret(n, vll(n, INF));
        for (int i = 0; i < n; i++) {
            ret[i][i] = 0;
            for (auto edge : edges[i]) {
                ret[i][edge.to] = edge.weight;
            }
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (ret[i][j] > ret[i][k] + ret[k][j]) {
                        ret[i][j] = ret[i][k] + ret[k][j];
                    }
                }
            }
        }
        return ret;
    }
    // Bellman-Ford法(負の重みに対応、負閉路検出可能)
    // @param start 探索始点
    // @return {dist, prev, has_negative_cycle} のタプル
    //         has_negative_cycleがtrueの場合、distの値は信頼できない
    std::tuple<vll, vi, bool> bellman_ford(int start) {
        vll dist(n, INF);
        vi prev(n, -1);
        dist[start] = 0;

        // 全頂点に対してエッジをn-1回緩和
        for (int i = 0; i < n - 1; i++) {
            bool updated = false;
            for (int u = 0; u < n; u++) {
                if (dist[u] == INF) continue;
                for (auto& [v, w] : edges[u]) {
                    if (dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        prev[v] = u;
                        updated = true;
                    }
                }
            }
            if (!updated) break;  // 早期終了
        }

        // n回目で更新があれば負閉路が存在する
        bool has_negative_cycle = false;
        for (int u = 0; u < n; u++) {
            if (dist[u] == INF) continue;
            for (auto& [v, w] : edges[u]) {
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
