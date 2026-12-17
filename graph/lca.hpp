#pragma once
#include <algorithm>
#include <cassert>
#include <queue>
#include <vector>

// ダブリングによる LCA（最近共通祖先）
class lca {
   private:
    int n, log_n = 1;
    std::vector<std::vector<int>> g;
    std::vector<std::vector<int>> par;
    std::vector<int> dep;
    bool built = false;

   public:
    explicit lca(int n) : n(n), g(n) { assert(n > 0); }

    explicit lca(const std::vector<std::vector<int>>& g, int root = 0)
        : n((int)g.size()), g(g) {
        assert(n > 0);
        build(root);
    }

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        g[u].push_back(v);
        g[v].push_back(u);
        built = false;
    }

    void build(int root = 0) {
        assert(0 <= root && root < n);
        log_n = 1;
        while ((1 << log_n) <= n) log_n++;
        par.assign(log_n, std::vector<int>(n, -1));
        dep.assign(n, -1);

        std::queue<int> q;
        dep[root] = 0;
        q.push(root);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int to : g[v]) {
                if (dep[to] != -1) continue;
                dep[to] = dep[v] + 1;
                par[0][to] = v;
                q.push(to);
            }
        }

        for (int k = 0; k + 1 < log_n; k++) {
            for (int v = 0; v < n; v++) {
                if (par[k][v] != -1) par[k + 1][v] = par[k][par[k][v]];
            }
        }
        built = true;
    }

    int depth(int v) const {
        assert(built && 0 <= v && v < n);
        return dep[v];
    }

    // v の k 個上の祖先（存在しなければ -1）
    int la(int v, int k) const {
        assert(built && 0 <= v && v < n && k >= 0);
        if (dep[v] < 0 || k > dep[v]) return -1;
        for (int i = 0; i < log_n && v != -1; i++) {
            if ((k >> i) & 1) v = par[i][v];
        }
        return v;
    }

    // u, v の最近共通祖先
    int query(int u, int v) const {
        assert(built && 0 <= u && u < n && 0 <= v && v < n);
        assert(dep[u] >= 0 && dep[v] >= 0);
        if (dep[u] < dep[v]) std::swap(u, v);
        u = la(u, dep[u] - dep[v]);
        if (u == v) return u;
        for (int k = log_n - 1; k >= 0; k--) {
            if (par[k][u] != par[k][v]) {
                u = par[k][u];
                v = par[k][v];
            }
        }
        return par[0][u];
    }

    // u, v 間の距離（辺の本数）
    int dist(int u, int v) const {
        int w = query(u, v);
        return dep[u] + dep[v] - 2 * dep[w];
    }

    // x が u-v パス上にあるか
    bool on_path(int u, int v, int x) const {
        return dist(u, x) + dist(x, v) == dist(u, v);
    }
};
