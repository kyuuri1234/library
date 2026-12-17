#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 座標圧縮
template <typename T>
class compress {
   private:
    std::vector<T> xs;
    bool built = false;

   public:
    compress() = default;
    explicit compress(std::vector<T> v) : xs(std::move(v)) { build(); }

    void add(const T& x) {
        xs.push_back(x);
        built = false;
    }

    void add(const std::vector<T>& v) {
        xs.insert(xs.end(), v.begin(), v.end());
        built = false;
    }

    void build() {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        built = true;
    }

    // x 以上の最小要素のインデックス（登録済みの値ならその圧縮後座標）
    int get(const T& x) const {
        assert(built);
        return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    }

    // x より大きい最小要素のインデックス（閉区間 [l, r] -> 半開区間 [get(l), upper(r)) に便利）
    int upper(const T& x) const {
        assert(built);
        return std::upper_bound(xs.begin(), xs.end(), x) - xs.begin();
    }

    bool contains(const T& x) const {
        assert(built);
        return std::binary_search(xs.begin(), xs.end(), x);
    }

    // 圧縮後の座標から元の値を復元
    const T& operator[](int i) const {
        assert(built);
        assert(0 <= i && i < (int)xs.size());
        return xs[i];
    }

    int size() const {
        assert(built);
        return (int)xs.size();
    }
};
