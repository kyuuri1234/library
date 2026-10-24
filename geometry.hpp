// 整数座標の幾何ライブラリ（競プロ用）
// 座標が |x|,|y| <= 1e9 程度なら、差分どうしの外積も long long に収まる（最大約 8e18）。
// それより大きい場合や、外積を足し合わせる場合（面積など）は __int128 を検討する。
#pragma once
#include <vector>
#include <algorithm>
using namespace std;
using ll = long long;

struct P {
    ll x, y;
    P(ll x = 0, ll y = 0) : x(x), y(y) {}
    P operator+(const P& o) const { return {x + o.x, y + o.y}; }
    P operator-(const P& o) const { return {x - o.x, y - o.y}; }
    P operator*(ll k) const { return {x * k, y * k}; }
    bool operator==(const P& o) const { return x == o.x && y == o.y; }
    bool operator<(const P& o) const { return x != o.x ? x < o.x : y < o.y; }  // 座標順（凸包用）
};

inline ll dot(P a, P b) { return a.x * b.x + a.y * b.y; }
inline ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }  // > 0 なら a→b は反時計回り
inline ll norm2(P a) { return a.x * a.x + a.y * a.y; }       // 距離の2乗（sqrt を避ける）
inline int sgn(ll v) { return (v > 0) - (v < 0); }

// c が有向直線 a→b の 左:1 / 右:-1 / 直線上:0
inline int ccw(P a, P b, P c) { return sgn(cross(b - a, c - a)); }

// ---------- 偏角 ----------

// 偏角が [0, π) なら 0、[π, 2π) なら 1
inline int half(P p) { return p.y < 0 || (p.y == 0 && p.x < 0); }

// 偏角の小さい順（x軸正方向から反時計回り）。原点は渡さないこと。
inline bool arg_less(P a, P b) {
    if (half(a) != half(b)) return half(a) < half(b);
    return cross(a, b) > 0;
}

inline void arg_sort(vector<P>& ps) { sort(ps.begin(), ps.end(), arg_less); }

// 偏角ソート済みの点列で、各 i について偏角が [θ_i, θ_i + π) にある点の個数の最大値
// （原点を通る直線で切った片側に入る点の最大数）。同一方向の点が無い前提。
inline int max_in_half_plane(vector<P> ps) {
    int n = ps.size();
    if (n == 0) return 0;
    arg_sort(ps);
    for (int i = 0; i < n; i++) ps.push_back(ps[i]);
    int ans = 0, r = 0;
    for (int l = 0; l < n; l++) {
        r = max(r, l + 1);
        while (r < l + n && cross(ps[l], ps[r]) > 0) r++;
        ans = max(ans, r - l);
    }
    return ans;
}

// ---------- 線分 ----------

// p が線分 ab 上（端点含む）にあるか
inline bool on_segment(P a, P b, P p) {
    return cross(b - a, p - a) == 0 && dot(a - p, b - p) <= 0;
}

// 線分 ab と cd が交わるか（端点での接触も含む）
inline bool seg_intersect(P a, P b, P c, P d) {
    int d1 = ccw(a, b, c), d2 = ccw(a, b, d);
    int d3 = ccw(c, d, a), d4 = ccw(c, d, b);
    if (d1 * d2 < 0 && d3 * d4 < 0) return true;
    return on_segment(a, b, c) || on_segment(a, b, d) ||
           on_segment(c, d, a) || on_segment(c, d, b);
}

// ---------- 多角形 ----------

// 面積の2倍（反時計回りなら正）。整数のまま扱える。
inline ll area2(const vector<P>& poly) {
    ll s = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) s += cross(poly[i], poly[(i + 1) % n]);
    return s;
}

// 点の多角形内外判定: 内部 2 / 境界上 1 / 外部 0
inline int contains(const vector<P>& poly, P p) {
    bool in = false;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i] - p, b = poly[(i + 1) % n] - p;
        if (cross(a, b) == 0 && dot(a, b) <= 0) return 1;
        if (a.y > b.y) swap(a, b);
        if (a.y <= 0 && 0 < b.y && cross(a, b) > 0) in = !in;
    }
    return in ? 2 : 0;
}

// 凸包（Andrew の Monotone Chain）。反時計回りで返す。辺上の点は除く。
inline vector<P> convex_hull(vector<P> ps) {
    sort(ps.begin(), ps.end());
    ps.erase(unique(ps.begin(), ps.end()), ps.end());
    int n = ps.size();
    if (n <= 2) return ps;
    vector<P> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(h[k - 1] - h[k - 2], ps[i] - h[k - 2]) <= 0) k--;
        h[k++] = ps[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && cross(h[k - 1] - h[k - 2], ps[i] - h[k - 2]) <= 0) k--;
        h[k++] = ps[i];
    }
    h.resize(k - 1);
    return h;
}
