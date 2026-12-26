#pragma once
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>

// 無向木（0-indexed）の基本ユーティリティ
// 直径・中心・重心・部分木サイズ・オイラーツアー（すべて非再帰実装）

struct tree_diameter_result {
    int dist;                  // 直径の長さ（辺の本数）
    int u, v;                  // 直径の両端点
    std::vector<int> path;     // u から v への単純パス（長さ dist + 1）
    std::vector<int> centers;  // 直径の中心（dist が偶数なら1頂点、奇数なら2頂点）
};

// 木の直径・パス・中心を求める O(N)
inline tree_diameter_result tree_diameter(
    const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    assert(n > 0);

    auto bfs = [&](int start) {
        std::vector<int> dist(n, -1), par(n, -1);
        std::queue<int> q;
        dist[start] = 0;
        q.push(start);
        int far = start;
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            far = cur;
            for (int nxt : g[cur]) {
                if (dist[nxt] != -1) continue;
                dist[nxt] = dist[cur] + 1;
                par[nxt] = cur;
                q.push(nxt);
            }
        }
        return std::make_tuple(far, dist, par);
    };

    auto [u, d1, p1] = bfs(0);
    auto [v, d2, par] = bfs(u);

    std::vector<int> path;
    for (int cur = v; cur != -1; cur = par[cur]) path.push_back(cur);
    std::reverse(path.begin(), path.end());

    int len = d2[v];
    std::vector<int> centers;
    if (len % 2 == 0) {
        centers.push_back(path[len / 2]);
    } else {
        centers.push_back(path[len / 2]);
        centers.push_back(path[len / 2 + 1]);
    }
    return {len, u, v, std::move(path), std::move(centers)};
}

// 木の重心（最大部分木サイズが N/2 以下の頂点、1個または2個）を求める O(N)
inline std::vector<int> tree_centroids(const std::vector<std::vector<int>>& g) {
    int n = (int)g.size();
    assert(n > 0);
    std::vector<int> par(n, -1), order;
    order.reserve(n);
    std::vector<int> st = {0};
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        order.push_back(v);
        for (int nxt : g[v]) {
            if (nxt == par[v]) continue;
            par[nxt] = v;
            st.push_back(nxt);
        }
    }

    std::vector<int> sub(n, 1), centroids;
    for (int i = n - 1; i >= 0; i--) {
        int v = order[i];
        int max_part = n - sub[v];
        for (int nxt : g[v]) {
            if (nxt == par[v]) continue;
            max_part = std::max(max_part, sub[nxt]);
        }
        if (max_part <= n / 2) centroids.push_back(v);
        if (par[v] != -1) sub[par[v]] += sub[v];
    }
    std::sort(centroids.begin(), centroids.end());
    return centroids;
}

// オイラーツアー・部分木サイズ・深さ（非再帰 DFS）O(N)
// 頂点 v の部分木は半開区間 [tin[v], tout[v]) に対応
struct euler_tour {
    int n;
    int root;
    std::vector<int> tin, tout;
    std::vector<int> parent, depth, sub_size;
    std::vector<int> order;  // 行きがけ順（order[tin[v]] == v）

    euler_tour() : n(0), root(0) {}
    explicit euler_tour(const std::vector<std::vector<int>>& g, int root = 0)
        : n((int)g.size()),
          root(root),
          tin(n, -1),
          tout(n, -1),
          parent(n, -1),
          depth(n, 0),
          sub_size(n, 0) {
        assert(n > 0 && 0 <= root && root < n);
        order.reserve(n);
        int timer = 0;
        // (頂点, 次に調べる隣接インデックス)
        std::vector<std::pair<int, int>> st;
        st.emplace_back(root, 0);
        tin[root] = timer++;
        order.push_back(root);

        while (!st.empty()) {
            auto& [v, idx] = st.back();
            if (idx < (int)g[v].size()) {
                int nxt = g[v][idx++];
                if (nxt == parent[v]) continue;
                parent[nxt] = v;
                depth[nxt] = depth[v] + 1;
                tin[nxt] = timer++;
                order.push_back(nxt);
                st.emplace_back(nxt, 0);
            } else {
                tout[v] = timer;
                sub_size[v] = tout[v] - tin[v];
                st.pop_back();
            }
        }
    }

    // 頂点 v の部分木が対応する半開区間 [l, r)
    std::pair<int, int> subtree_range(int v) const {
        assert(0 <= v && v < n);
        return {tin[v], tout[v]};
    }

    // u が v の祖先（u == v を含む）か判定
    bool is_ancestor(int u, int v) const {
        assert(0 <= u && u < n && 0 <= v && v < n);
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }
};
