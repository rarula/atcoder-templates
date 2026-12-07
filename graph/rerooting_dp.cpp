#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
template <class E, class V, E (*merge)(E, E), E (*e)(), E (*put_edge)(V, int), V (*put_vertex)(E, int)>
struct RerootingDP {
private:
    struct Edge {
        int to;
        int idx, rev;
        Edge(int to, int idx, int rev) : to(to), idx(idx), rev(rev) {}
    };
    int n;
    int root_;
    vector<vector<Edge>> g;
    vector<vector<E>> out; // out[v][i] := put_edge(隣接頂点 nv 側の部分木の状態, idx(v -> nv))
    bool built;

public:
    // n 頂点 0 辺のグラフを作る
    // O(n)
    RerootingDP(int n) : n(n), g(n), out(n), built(false) {}

    // - 頂点 u から v へ辺番号が uv_idx の有向辺を追加する
    // - 頂点 v から u へ辺番号が vu_idx の有向辺を追加する
    // 償却 O(1)
    void add_edge(int u, int v, int uv_idx, int vu_idx) {
        int u_siz = g[u].size();
        int v_siz = g[v].size();
        g[u].emplace_back(v, uv_idx, v_siz);
        g[v].emplace_back(u, vu_idx, u_siz);
        built = false;
    }

    // 頂点 root を根とした木DPを行い、長さ n の配列 dp を返す
    // - dp[v] := 根が頂点 root であるような根付き木における、頂点 v を根とする部分木の状態
    // O(n)
    vector<V> build(int root = 0) {
        root_ = root;
        vector<V> dp(n);
        auto dfs = [&](auto self, int v, int parent) -> void {
            int deg = g[v].size();
            out[v].assign(deg, e());
            E prod = e();
            for (int i = 0; i < deg; i++) {
                auto [nv, idx, rev] = g[v][i];
                if (nv == parent) continue;
                self(self, nv, v);
                E x = put_edge(dp[nv], idx);
                out[v][i] = x;
                prod = merge(prod, x);
            }
            dp[v] = put_vertex(prod, v);
        };
        dfs(dfs, root, -1);
        built = true;
        return dp;
    }

    // 全方位木DPを行い、長さ n の配列 res を返す
    // - res[v] := 頂点 v を根とする根付き木の状態
    // O(n)
    vector<V> reroot() {
        assert(built);
        vector<V> res(n);
        auto dfs = [&](auto self, int v, int parent) -> void {
            {// スコープを絞って再帰する前に破棄する
                int deg = g[v].size();
                vector<E> prefix(deg+2, e()), suffix(deg+2, e());
                for (int i = 0; i < deg; i++) {
                    prefix[i+1] = merge(prefix[i], out[v][i]);
                }
                for (int i = deg-1; i >= 0; i--) {
                    suffix[i+1] = merge(out[v][i], suffix[i+2]);
                }
                res[v] = put_vertex(prefix[deg], v);
                for (int i = 0; i < deg; i++) {
                    auto [nv, idx, rev] = g[v][i];
                    if (nv == parent) continue;
                    E prod = merge(prefix[i], suffix[i+2]);
                    out[nv][rev] = put_edge(put_vertex(prod, v), g[nv][rev].idx);
                }
            }
            for (auto [nv, idx, rev] : g[v]) {
                if (nv == parent) continue;
                self(self, nv, v);
            }
        };
        dfs(dfs, root_, -1);
        return res;
    }
};
