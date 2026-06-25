#include <vector>
//O(\alpha(n))実装
template <class T>
struct union_find {
    //0-index
    private:
    std::vector<T> par, rank, siz;
    public:
    union_find(int n) : par(n, -1), rank(n, 0), siz(n, 1) {}
    int root(int x) {
        if (par[x] == -1) return x;
        return par[x] = root(par[x]);
    }
    bool issame(int x, int y) { return root(x) == root(y); }
    bool unite(int x, int y) {
        int rx = root(x), ry = root(y);
        if (rx == ry) return false;
        if (rank[rx] < rank[ry]) std::swap(rx, ry);
        par[ry] = rx;
        if (rank[rx] == rank[ry]) rank[rx]++;
        siz[rx] += siz[ry];
        return true;
    }
    int size(int x) { return siz[root(x)]; }
};
