#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
// op には結合律・冪等性を満たす演算を要求する。交換律は要求しない。
template<class T, T (*op)(T, T)>
struct SparseTable {
private:
    int n;
    vector<vector<T>> table;

    static int floor_log(int n) {
        return 31 - __builtin_clz(n);
    }

public:
    // 配列 seq を元に Sparse Table を構築する
    // O(n log n)
    SparseTable(const vector<T>& seq) : n(seq.size()) {
        int K = 0;
        while ((1 << (K + 1)) <= n) {
            K++;
        }
        table.resize(K + 1);
        table[0] = seq;
        for (int k = 1; k <= K; k++) {
            int m = n - (1 << k);
            table[k].resize(m + 1);
            for (int i = 0; i <= m; i++) {
                table[k][i] = op(table[k-1][i], table[k-1][i + (1 << (k-1))]);
            }
        }
    }

    // 区間 [l, r) の演算結果を返す
    // O(1)
    T query(int l, int r) const {
        assert(0 <= l && l < r && r <= n);
        int k = floor_log(r - l);
        return op(table[k][l], table[k][r - (1 << k)]);
    }
};
