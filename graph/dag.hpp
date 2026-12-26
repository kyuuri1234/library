#pragma once
#include <algorithm>
#include <atcoder/scc>
#include <cassert>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

// 有向・無向グラフの典型アルゴリズム（0-indexed）
// - トポロジカルソート（通常 / 辞書順最小）
// - 二部グラフ判定 ＋ 奇閉路復元
// - 強連結成分分解（ACL scc_graph）＋ DAG 縮約

// トポロジカルソート O(V + E)
// @return {order, is_dag}（閉路があれば is_dag == false）
inline std::pair<std::vector<int>, bool> topological_sort(
    const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : g[u]) indeg[v]++;
    }
    std::queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    std::vector<int> order;
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : g[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    return {order, (int)order.size() == n};
}

// 辞書順最小トポロジカルソート O((V + E) log V)
inline std::pair<std::vector<int>, bool> topological_sort_lex(
    const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : g[u]) indeg[v]++;
    }
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) pq.push(i);
    }
    std::vector<int> order;
    order.reserve(n);
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        order.push_back(u);
        for (int v : g[u]) {
            if (--indeg[v] == 0) pq.push(v);
        }
    }
    return {order, (int)order.size() == n};
}

struct bipartite_result {
    bool is_bipartite;
    std::vector<int> color;      // 二部グラフなら各頂点 0 または 1
    std::vector<int> odd_cycle;  // 二部グラフでない場合、奇閉路の頂点列（長さ3以上の奇数）
};

// 無向グラフの二部グラフ判定 ＋ 奇閉路復元（非連結対応）O(V + E)
inline bipartite_result bipartite_check(
    const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    std::vector<int> color(n, -1), par(n, -1), depth(n, 0);

    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;
        std::queue<int> q;
        color[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    par[v] = u;
                    depth[v] = depth[u] + 1;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    // BFS 木上の u-v パス + 辺 (u, v) で奇閉路を復元
                    std::vector<int> left, right;
                    int a = u, b = v;
                    while (depth[a] > depth[b]) {
                        left.push_back(a);
                        a = par[a];
                    }
                    while (depth[b] > depth[a]) {
                        right.push_back(b);
                        b = par[b];
                    }
                    while (a != b) {
                        left.push_back(a);
                        right.push_back(b);
                        a = par[a];
                        b = par[b];
                    }
                    left.push_back(a);
                    std::reverse(right.begin(), right.end());
                    left.insert(left.end(), right.begin(), right.end());
                    return {false, std::move(color), std::move(left)};
                }
            }
        }
    }
    return {true, std::move(color), {}};
}

struct scc_dag_result {
    int comp_cnt;                          // 強連結成分の個数
    std::vector<int> comp_id;              // 各頂点が属する成分番号（トポロジカル順）
    std::vector<std::vector<int>> groups;  // 各成分に属する頂点一覧
    std::vector<std::vector<int>> dag;     // 縮約後の DAG（重複辺・自己ループ除去済み）
};

// 強連結成分分解（ACL scc_graph）＋ DAG 縮約 O(V + E log E)
inline scc_dag_result condense_scc(
    int n, const std::vector<std::pair<int, int>>& edges) {
    atcoder::scc_graph sc(n);
    for (auto [u, v] : edges) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        sc.add_edge(u, v);
    }
    auto groups = sc.scc();
    int k = (int)groups.size();
    std::vector<int> comp_id(n, -1);
    for (int i = 0; i < k; i++) {
        for (int v : groups[i]) comp_id[v] = i;
    }
    std::vector<std::vector<int>> dag(k);
    for (auto [u, v] : edges) {
        int cu = comp_id[u], cv = comp_id[v];
        if (cu != cv) dag[cu].push_back(cv);
    }
    for (int i = 0; i < k; i++) {
        std::sort(dag[i].begin(), dag[i].end());
        dag[i].erase(std::unique(dag[i].begin(), dag[i].end()), dag[i].end());
    }
    return {k, std::move(comp_id), std::move(groups), std::move(dag)};
}
