# 競技プログラミング用ライブラリ

C++ 向けの競技プログラミング用ライブラリ集です（一部 AtCoder Library に依存）。

## 一覧

| ファイル | 内容 | 依存 |
| --- | --- | --- |
| `geometry.hpp` | 整数座標の2次元幾何 | 標準ライブラリ |
| `graph/weighted_graph.hpp` | 重み付きグラフ・最短路（`graph/edge.hpp` を使用） | 標準ライブラリ |
| `graph/lca.hpp` | ダブリング LCA・木上の距離 | 標準ライブラリ |
| `graph/tree_utils.hpp` | 木の直径・中心・重心・オイラーツアー | 標準ライブラリ |
| `graph/dag.hpp` | トポロジカルソート・二部グラフ判定/奇閉路復元・SCC縮約DAG | ACL (`atcoder/scc`) |
| `union_find.hpp` | Union-Find（素集合データ構造） | 標準ライブラリ |
| `compress.hpp` | 座標圧縮 | 標準ライブラリ |
| `interval_count.hpp` | 座標圧縮付き Fenwick Tree による区間個数集計 | ACL (`atcoder/fenwicktree`), `compress.hpp` |
| `doubling.hpp` | ダブリング（単純遷移・モノイド積付き） | 標準ライブラリ |
| `rolling_hash.hpp` | mod $2^{61}-1$ ローリングハッシュ・LCP | 標準ライブラリ |
| `comb.hpp` | 二項係数（`nCr` / `nPr` / `nHr`、自動拡張） | ACL (`atcoder/modint`) |
| `sieve.hpp` | 線形篩・高速素因数分解・約数列挙 | 標準ライブラリ |
| `program.cpp` | 解答用テンプレート | GCC / ACL (`atcoder/all`) |

---

## 各ファイルの仕様

### `geometry.hpp`

整数座標（`ll = long long`）の2次元点・ベクトル `P` と各種幾何関数。`|x|, |y| <= 1e9` 程度であれば差分同士の外積も `long long` に収まります。

- **基本演算**
  - `P(ll x = 0, ll y = 0)`: `+`, `-`, `* (ll)`, `==`, `<`（x, y の辞書順）
  - `dot(a, b)` / `cross(a, b)` / `norm2(a)` / `sgn(v)`
  - `ccw(a, b, c)`: `a -> b` に対して `c` が左 `1` / 右 `-1` / 直線上 `0`
- **偏角**
  - `arg_less(a, b)` / `arg_sort(ps)`: x軸正方向から反時計回りに偏角ソート（原点は渡さないこと）
  - `max_in_half_plane(ps)`: 偏角幅 `[θ, θ + π)` に収まる点の最大数（同一方向の点が無い前提）
- **線分**
  - `on_segment(a, b, p)`: 点 `p` が線分 `ab` 上（端点含む）にあるか
  - `seg_intersect(a, b, c, d)`: 線分 `ab` と `cd` が交差・接触するか
- **多角形**
  - `area2(poly)`: 符号付き面積の 2 倍（反時計回りで正）
  - `contains(poly, p)`: 内外判定（内部 `2` / 境界上 `1` / 外部 `0`）
  - `convex_hull(ps)`: 凸包（Monotone Chain、反時計回り、辺上の点は除く）

---

### `graph/weighted_graph.hpp`（`graph/edge.hpp`）

重み付きグラフ `weighted_graph`（0-indexed、到達不能時の距離 `INF = 1e18`）。

- `weighted_graph(int n)` / `weighted_graph(int n, bool isDirected)`: 頂点数 `n` で初期化（デフォルトは無向）
- `add_edge(int u, int v, ll weight)`: 辺を追加（重みは `long long` 対応）
- `get_n()`: 頂点数を取得
- `dijkstra(int start)` / `dijkstra(const vector<int>& starts)` -> `pair<vector<ll>, vector<int>>`: `{dist, prev}` を返却（非負辺、単一/多始点対応）
- `bfs01(int start)` / `bfs01(const vector<int>& starts)` -> `pair<vector<ll>, vector<int>>`: `{dist, prev}` を返却（重み 0/1 辺専用 $O(V + E)$）
- `restore_path(const vector<int>& prev, int goal)` -> `vector<int>`: `prev` から `goal` までの経路を復元
- `floyd_warshall()` -> `vector<vector<ll>>`: 全点対間最短距離行列を返却（多重辺・負辺の非到達スキップ対応）
- `bellman_ford(int start)` -> `tuple<vector<ll>, vector<int>, bool>`: `{dist, prev, has_negative_cycle}` を返却（負辺・負閉路検出対応）

---

### `graph/lca.hpp`

ダブリングによる LCA（最近共通祖先）`lca`（0-indexed、構築 $O(N \log N)$・クエリ $O(\log N)$）。

- `lca(int n)` + `add_edge(u, v)` + `build(int root = 0)` / `lca(const vector<vector<int>>& g, int root = 0)`: 木の構築
- `query(u, v)`: `u, v` の最近共通祖先
- `dist(u, v)`: 2点間の距離（辺の本数）
- `depth(v)`: 根からの深さ
- `la(v, k)`: `v` の `k` 個上の祖先（存在しなければ `-1`）
- `on_path(u, v, x)`: `x` が `u-v` パス上にあるか判定

---

### `graph/tree_utils.hpp`

無向木（0-indexed）の典型ユーティリティ（すべて非再帰実装）。

- `tree_diameter(g)` -> `tree_diameter_result`: 直径の長さ `dist`・両端点 `u, v`・パス `path`・中心 `centers`（1個または2個）を返却（$O(N)$）
- `tree_centroids(g)` -> `vector<int>`: 木の重心（最大部分木サイズが $\lfloor N/2 \rfloor$ 以下の頂点、1個または2個）を返却（$O(N)$）
- `euler_tour(g, root = 0)`: `tin` / `tout` / `parent` / `depth` / `sub_size` / `order` を構築（$O(N)$）
  - `subtree_range(v)`: 部分木に対応する半開区間 `[tin[v], tout[v])`
  - `is_ancestor(u, v)`: `u` が `v` の祖先か判定

---

### `graph/dag.hpp`

有向・無向グラフの典型アルゴリズム（0-indexed）。

- `topological_sort(g)` -> `pair<vector<int>, bool>`: トポロジカル順と DAG かどうかを返却（$O(V + E)$）
- `topological_sort_lex(g)` -> `pair<vector<int>, bool>`: 辞書順最小のトポロジカル順を返却（$O((V + E) \log V)$）
- `bipartite_check(g)` -> `bipartite_result`: 非連結対応の二部グラフ判定（`is_bipartite`, `color`）。二部グラフでない場合は奇閉路の頂点列 `odd_cycle` を復元（$O(V + E)$）
- `condense_scc(n, edges)` -> `scc_dag_result`: ACL `scc_graph` による強連結成分分解と重複辺除去済みの縮約 DAG（`comp_cnt`, `comp_id`, `groups`, `dag`）を構築

---

### `union_find.hpp`

経路圧縮・ランク併合による `union_find<T>`（0-indexed、計算量 $O(\alpha(n))$）。

- `union_find(int n)`: `n` 要素で初期化
- `root(int x)`: 根を返却
- `issame(int x, int y)`: 同じ連結成分か判定
- `unite(int x, int y)`: 併合（すでに同集合なら `false`）
- `size(int x)`: `x` が属する連結成分のサイズ

---

### `compress.hpp`

ソート済み `std::vector` による座標圧縮 `compress<T>`（0-indexed）。`fenwick_tree` や `segtree` と組み合わせて使用します。

- `compress()` / `compress(vector<T> v)`: 初期化（`v` を渡した場合は自動で `build()`）
- `add(x)` / `add(v)`: 候補値を追加（追加後は `build()` を呼ぶ）
- `build()`: ソート・重複除去を実行
- `get(x)`: `x` 以上の最小要素のインデックス（`lower_bound`）
- `upper(x)`: `x` より大きい最小要素のインデックス（`upper_bound`、閉区間 `[l, r]` を半開区間 `[get(l), upper(r))` に変換する際に便利）
- `contains(x)`: `x` が登録されているか判定
- `operator[](i)`: 圧縮後の座標 `i` から元の値を復元
- `size()`: 圧縮後の要素数

---

### `interval_count.hpp`

`compress<T>` を用いた座標圧縮付き Fenwick Tree ラッパー `interval_count<T>`。

- `interval_count(vector<T> v)`: 扱う候補値 `v` を先読みして座標圧縮
- `add(T val, int delta = 1)` / `erase(T val)`: `val` の個数を `+delta` / `-1`（未登録値なら `false`）
- `sum(T l, T r)`: 半開区間 `[l, r)` に含まれる個数を返却（`l <= r`）
- `sum_closed(T l, T r)`: 閉区間 `[l, r]` に含まれる個数を返却（`l <= r`）

---

### `doubling.hpp`

Functional Graph 上のダブリング（0-indexed、構築 $O(N \log K)$・クエリ $O(\log K)$）。

- `doubling(to, max_k)`: 1ステップ先 `to[v]`（行き先なしは `-1`）から最大 `max_k` 回の遷移表を構築
  - `move(v, k)`: 頂点 `v` から `k` ステップ後の頂点を返却
- `doubling_monoid<S, op, e>(to, w, max_k)`: 遷移と同時にモノイド積を集約
  - `prod(v, k)` -> `pair<int, S>`: `{到達頂点, 重みの総積}` を返却

---

### `rolling_hash.hpp`

mod $2^{61}-1$・実行時ランダム基数のローリングハッシュ `rolling_hash`。

- `rolling_hash(const string& s)` / `rolling_hash(const vector<T>& v)`: ハッシュ前計算（$O(N)$）
- `get(l, r)`: 半開区間 `[l, r)` のハッシュ値（$O(1)$）
- `concat(h1, h2, len2)`: ハッシュ `h1` と長さ `len2` のハッシュ `h2` を連結（$O(1)$）
- `lcp(l1, r1, l2, r2)` / `lcp(rh1, l1, r1, rh2, l2, r2)`: 最長共通接頭辞長（$O(\log N)$）

---

### `comb.hpp`

ACL の `modint` に対応した二項係数 `comb<Mint = atcoder::modint998244353>`。サイズ不足時は自動で拡張します。

- `comb(int n = 0)`: 初期化（`n` まで事前計算）
- `C(n, r)` / `P(n, r)` / `H(n, r)`: 二項係数・順列・重複組合せ（範囲外は `0`、`H(0, 0) = 1`）
- `fact(n)` / `ifact(n)` / `inv(n)`: $n!$, $(n!)^{-1}$, $n^{-1}$

---

### `sieve.hpp`

線形篩（$O(N)$）による素数判定・高速素因数分解・約数列挙 `sieve`。

- `sieve(int n = 1)`: `n` 以下の最小素因数 `spf` と素数一覧 `primes` を前計算
- `is_prime(x)`: 素数判定（$O(1)$）
- `factorize(x)`: `1 <= x <= n` の素因数分解 `vector<pair<int, int>>`（$O(\log x)$）
- `divisors(x)`: `1 <= x <= n` の約数を昇順で返却
- `factorize_ll(long long x)`: `1 <= x <= n^2` の単発素因数分解 `vector<pair<long long, int>>`

---

### `program.cpp`

`bits/stdc++.h`・`atcoder/all` 前提の競プロ用テンプレート。高速入出力、型エイリアス（`ll`, `vl`, `v2`, `pii`, `pll` 等）、`pair` / `vector` の `operator>>`、`rep` / `REP` / `all` / `rall` / `Yes` / `No` / `debug` マクロを収録。
