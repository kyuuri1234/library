#pragma once
#include <atcoder/fenwicktree>
#include <cassert>
#include <utility>
#include <vector>

#include "compress.hpp"

// 座標圧縮付き Fenwick Tree ラッパー
// クエリを先読みして、大きい値に対して区間個数集計を行う
template <typename T>
class interval_count {
   private:
    compress<T> _comp;
    atcoder::fenwick_tree<int> _ft;

   public:
    explicit interval_count(std::vector<T> v)
        : _comp(std::move(v)), _ft(_comp.size()) {}

    bool add(const T& val, int delta = 1) {
        if (!_comp.contains(val)) return false;
        _ft.add(_comp.get(val), delta);
        return true;
    }

    bool erase(const T& val) { return add(val, -1); }

    // 半開区間 [l, r) に含まれる要素の個数
    int sum(const T& l, const T& r) {
        assert(l <= r);
        return _ft.sum(_comp.get(l), _comp.get(r));
    }

    // 閉区間 [l, r] に含まれる要素の個数
    int sum_closed(const T& l, const T& r) {
        assert(l <= r);
        return _ft.sum(_comp.get(l), _comp.upper(r));
    }
};
