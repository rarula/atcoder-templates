#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "../data-structures/segment_tree.cpp"

// from https://github.com/rarula/atcoder-templates
struct LCA {
private:
    const static int inf = 1 << 29;
    struct S {
        int v, depth;
        S(int v, int depth) : v(v), depth(depth) {}
    };
    static S op(S a, S b) {
        if (a.depth < b.depth) return a;
        return b;
    }
    static S e() {
        return S(-1, inf);
    }

    bool built;
    int n;
    vector<vector<int>> g;
    vector<int> in, dep;
    Segtree<S,op,e> seg;

public:
    // n 頂点 0 辺の木を作る
    // O(n)
    LCA(int n) : built(false), n(n), g(n), in(n), dep(n), seg(0) {}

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
    // O(n)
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
        seg = Segtree<S,op,e>(tour);
        built = true;
    }

    // 頂点 root を根とする木として、頂点 u, v のLCAを返す
    // O(log n)
    int lca(int u, int v) const {
        assert(built);
        assert(0 <= u && u < n);
        assert(0 <= v && v < n);
        int l = min(in[u], in[v]);
        int r = max(in[u], in[v]);
        S s = seg.prod(l, r + 1);
        return s.v;
    }

    // 頂点 root を根とする木として、頂点 u, v 間の辺の数を返す
    // O(log n)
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
