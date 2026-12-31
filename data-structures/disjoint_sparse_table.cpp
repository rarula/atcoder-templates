#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
// op には結合律を満たす演算を要求する。交換律・冪等性は要求しない。
template<class T, T (*op)(T, T)>
struct DisjointSparseTable {
private:
    int n;
    vector<T> seq;
    vector<vector<T>> table;

    static int floor_log(int n) {
        return 31 - __builtin_clz(n);
    }

public:
    // 配列 seq を元に Disjoint Sparse Table を構築する
    // O(n log n)
    DisjointSparseTable(const vector<T>& seq) : n(seq.size()), seq(seq) {
        int K = 0;
        while ((1 << K) < n) {
            K++;
        }
        table.resize(K, seq);
        for (int k = 0; k < K; k++) {
            int w = 1 << k;
            for (int a = 0; a + w < n; a += 2 * w) {
                int b = a + 2 * w;
                int c = a + w;
                b = min(b, n);
                for (int i = c-2; i >= a; i--) {
                    table[k][i] = op(seq[i], table[k][i+1]);
                }
                for (int i = c+1; i < b; i++) {
                    table[k][i] = op(table[k][i-1], seq[i]);
                }
            }
        }
    }

    // 区間 [l, r) の演算結果を返す
    // O(1)
    T query(int l, int r) const {
        assert(0 <= l && l < r && r <= n);
        if (r - l == 1) return seq[l];
        int k = floor_log(l ^ (r - 1));
        return op(table[k][l], table[k][r - 1]);
    }
};
