#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
template<class F, F (*composition)(F, F), F (*id)()>
struct DualSegtree {
private:
    int n; // 元の要素数
    int size; // n以上で最小の2べき
    int log; // 根から葉までの層の差
    vector<F> lazy;
    vector<bool> has_lazy;

    void apply_node(int p, F f) {
        lazy[p] = composition(f, lazy[p]);
        if (p < size) has_lazy[p] = true;
    }

    void push(int p) {
        if (!has_lazy[p]) return;
        apply_node(2*p+0, lazy[p]);
        apply_node(2*p+1, lazy[p]);
        lazy[p] = id();
        has_lazy[p] = false;
    }

    void propagate(int p) {
        for (int i = log; i >= 1; i--) push(p >> i);
    }

public:
    // 長さ n の配列を作る。初期値はすべて id() 。
    // O(n)
    DualSegtree(int n) : n(n) {
        size = 1;
        log = 0;
        while (size < n) {
            size *= 2;
            log++;
        }
        lazy.resize(2 * size, id());
        has_lazy.resize(size, false);
    }

    // 長さ seq.size() の配列を作る。初期値は seq に基づいた値になる。
    // O(n)
    DualSegtree(const vector<F>& seq) : DualSegtree(seq.size()) {
        for (int i = 0; i < n; i++) lazy[size+i] = seq[i];
    }

    // p 番目の値を val に更新する
    // O(log n)
    void set(int p, F val) {
        assert(0 <= p && p < n);
        p += size;
        propagate(p);
        lazy[p] = val;
    }

    // p 番目の値を返す
    // O(log n)
    F get(int p) {
        assert(0 <= p && p < n);
        p += size;
        propagate(p);
        return lazy[p];
    }

    // p 番目の値を作用 f で更新する
    // O(log n)
    void apply(int p, F f) {
        assert(0 <= p && p < n);
        p += size;
        propagate(p);
        apply_node(p, f);
    }

    // 区間 [l, r) の値を作用 f で更新する
    // O(log n)
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        l += size;
        r += size;
        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        while (l < r) {
            if (l & 1) apply_node(l++, f);
            if (r & 1) apply_node(--r, f);
            l >>= 1;
            r >>= 1;
        }
    }
};
