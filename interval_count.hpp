#include <algorithm>
#include <atcoder/fenwicktree>
#include <map>
#include <vector>
// フェニック木のラッパー
// クエリを先読みして、大きい値に対して集計をする
template <typename T>
class interval_count {
   private:
    std::map<T, int> _mapping;
    atcoder::fenwick_tree<int> _ft;

   public:
    interval_count(std::vector<T> v) {
        int idx = 0;
        std::sort(v.begin(), v.end());
        for (T i : v) {
            if (!_mapping.count(i)) {
                _mapping.insert(std::pair<T, int>(i, idx++));
            }
        }
        _ft = atcoder::fenwick_tree<int>(idx);
    }
    bool add(T val) {
        if (!_mapping.count(val)) return false;
        _ft.add(_mapping[val], 1);
        return true;
    }

    bool erase(T val) {
        if (!_mapping.count(val)) return false;
        _ft.add(_mapping[val], -1);
        return true;
    }

    int sum(T l, T r) {
        assert(l <= r);

        auto left = _mapping.lower_bound(l);
        auto right = _mapping.lower_bound(r);

        int li = (left == _mapping.end() ? _mapping.size() : left->second);
        int ri = (right == _mapping.end() ? _mapping.size() : right->second);

        return _ft.sum(li, ri);
    }
};
