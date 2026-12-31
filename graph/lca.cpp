#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "../data-structures/sparse_table.cpp"

// from https://github.com/rarula/atcoder-templates
struct LCA {
private:
    struct S {
        int v, depth;
        S() = default;
        S(int v, int depth) : v(v), depth(depth) {}
    };
    static S op(S a, S b) {
        if (a.depth < b.depth) return a;
        return b;
    }

    bool built;
    int n;
    vector<vector<int>> g;
    vector<int> in, dep;
    SparseTable<S,op> table;

public:
    // n 頂点 0 辺の木を作る
    // O(n)
    LCA(int n) : built(false), n(n), g(n), in(n), dep(n), table(vector<S>()) {}

    // 頂点 u と v を双方向に結ぶ辺を追加する
    // 償却 O(1)
    void add_edge(int u, int v) {
        assert(0 <= u && u < n);
        assert(0 <= v && v < n);
        g[u].push_back(v);
        g[v].push_back(u);
        built = false;
    }

    // 頂点 root を根とする木として、LCAクエリのための前計算を行う
    // O(n log n)
    void build(int root = 0) {
        assert(0 <= root && root < n);
        vector<S> tour;
        auto dfs = [&](auto self, int v, int prev, int d) -> void {
            dep[v] = d;
            in[v] = tour.size();
            tour.emplace_back(v, d);
            for (auto nv : g[v]) {
                if (nv == prev) continue;
                self(self, nv, v, d + 1);
                tour.emplace_back(v, d);
            }
        };
        dfs(dfs, root, -1, 0);
        table = SparseTable<S,op>(tour);
        built = true;
    }

    // 頂点 root を根とする木として、頂点 u, v のLCAを返す
    // O(1)
    int lca(int u, int v) const {
        assert(built);
        assert(0 <= u && u < n);
        assert(0 <= v && v < n);
        int l = min(in[u], in[v]);
        int r = max(in[u], in[v]);
        S s = table.query(l, r + 1);
        return s.v;
    }

    // 頂点 root を根とする木として、頂点 u, v 間の辺の数を返す
    // O(1)
    int dist(int u, int v) const {
        assert(built);
        assert(0 <= u && u < n);
        assert(0 <= v && v < n);
        int a = lca(u, v);
        return (dep[a] - dep[u]) + (dep[a] - dep[v]);
    }

    // 頂点 root を根とする木として、頂点 v の深さを返す (0-indexed)
    // O(1)
    int depth(int v) const {
        assert(built);
        assert(0 <= v && v < n);
        return dep[v];
    }
};
